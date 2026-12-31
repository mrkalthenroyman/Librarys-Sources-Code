/*
 * Deterministic abstract model for the Resource Manager Data Stream lifecycle.
 *
 * This is not a miniaudio integration test and does not create worker threads.
 * It replays selected interleavings explicitly to check page transitions,
 * mapping leases, generation invalidation, job publication, ticket retirement,
 * seek, and close. Real atomic ordering, decoder/VFS behavior, and audio-device
 * timing require separate integration and concurrency tests.
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_COUNT 2U
#define JOB_CAPACITY 16U

typedef enum { R_OK, R_BUSY, R_INVALID, R_FAILED, R_CLOSED, R_OVERFLOW } Result;
typedef enum {
    S_READY, S_READ, S_MAP, S_SEEK, S_CLOSING, S_FAILED,
    S_FAILED_READ, S_FAILED_MAP, S_CLEANED
} State;
typedef enum { J_REFILL, J_SEEK } JobType;

typedef struct {
    uint32_t generation;
    uint32_t frames;
    int valid;
} Page;

typedef struct {
    int active;
    uint32_t page;
    uint32_t generation;
    uint64_t cursor;
    uint32_t maximum;
} Lease;

typedef struct {
    int active;
    uint32_t consumed_page;
    uint32_t next_page;
    uint64_t next_cursor;
    uint64_t absolute_after_consume;
} Pending;

typedef struct {
    int used;
    uint32_t ticket;
    JobType type;
    uint32_t page;
    uint32_t expected_generation;
    uint32_t expected_generation_pair[PAGE_COUNT];
    int published;
    int started;
    int retired;
} Job;

typedef struct {
    State state;
    Page page[PAGE_COUNT];
    uint32_t current_page;
    uint32_t page_capacity;
    uint64_t relative_cursor;
    uint64_t absolute_cursor;
    Lease lease;
    Pending pending;
    uint32_t next_ticket;
    uint32_t execution_pointer;
    uint64_t retired_count;
    uint32_t fail_posts;
    Job jobs[JOB_CAPACITY];
    uint32_t job_count;
} Stream;

static uint32_t checks;
static uint32_t failures;

#define CHECK(expr) do { \
    checks += 1U; \
    if (!(expr)) { \
        (void)fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); \
        failures += 1U; \
        return 0; \
    } \
} while (0)

static Job* find_job(Stream* s, uint32_t ticket)
{
    uint32_t i;
    for (i = 0; i < s->job_count; ++i) {
        if (s->jobs[i].used && s->jobs[i].ticket == ticket) return &s->jobs[i];
    }
    return NULL;
}

static void init_stream(Stream* s, uint32_t page_capacity)
{
    (void)memset(s, 0, sizeof(*s));
    s->state = S_READY;
    s->page_capacity = page_capacity;
    s->page[0].generation = 1U;
    s->page[1].generation = 1U;
    s->page[0].frames = page_capacity;
    s->page[1].frames = page_capacity;
    s->page[0].valid = 1;
    s->page[1].valid = 1;
}

/* Ticket reservation and queue admission are one serialized transaction.
 * A failed post rolls back the provisional reservation before returning.
 * Successful jobs remain unpublished until the caller commits stream metadata.
 */
static Result admit(Stream* s, JobType type, uint32_t page,
                    uint32_t expected, uint32_t gen0, uint32_t gen1, Job** out)
{
    Job* j;
    uint32_t ticket;

    if (out == NULL) return R_INVALID;
    *out = NULL;
    if (s->job_count >= JOB_CAPACITY) return R_BUSY;

    ticket = s->next_ticket;
    s->next_ticket += 1U;

    if (s->fail_posts != 0U) {
        s->fail_posts -= 1U;
        s->next_ticket -= 1U;
        return R_BUSY;
    }

    j = &s->jobs[s->job_count];
    (void)memset(j, 0, sizeof(*j));
    j->used = 1;
    j->ticket = ticket;
    j->type = type;
    j->page = page;
    j->expected_generation = expected;
    j->expected_generation_pair[0] = gen0;
    j->expected_generation_pair[1] = gen1;
    s->job_count += 1U;
    *out = j;
    return R_OK;
}

static Result publish(Job* j)
{
    if (j == NULL || !j->used || j->published || j->retired) return R_INVALID;
    j->published = 1;
    return R_OK;
}

/* Models a consumer that dequeues before the producer publishes its commit. */
static Result worker_start(Stream* s, Job* j)
{
    if (j == NULL || !j->used || j->started || j->retired) return R_INVALID;
    if (!j->published || j->ticket != s->execution_pointer) return R_BUSY;
    j->started = 1;
    return R_OK;
}

static Result retire(Stream* s, Job* j)
{
    if (j == NULL || !j->used || !j->started || j->retired) return R_INVALID;
    if (j->ticket != s->execution_pointer) return R_INVALID;
    j->retired = 1;
    s->execution_pointer += 1U;
    s->retired_count += 1U;
    return R_OK;
}

static void fail_stream(Stream* s)
{
    if (s->state == S_READ) s->state = S_FAILED_READ;
    else if (s->state == S_MAP) s->state = S_FAILED_MAP;
    else if (s->state != S_CLOSING && s->state != S_CLEANED) s->state = S_FAILED;
    s->pending.active = 0;
}

static void cleanup_if_drained(Stream* s)
{
    if (s->state == S_CLOSING && s->execution_pointer == s->next_ticket) {
        s->page[0].valid = 0;
        s->page[1].valid = 0;
        s->state = S_CLEANED;
    }
}

/* Queue the refill for the consumed physical page. The destination page need
 * not be valid yet: accepting both page jobs is necessary for the two-page
 * pipeline. map() remains BUSY while the selected page is not yet valid.
 */
static Result retry_transition(Stream* s)
{
    uint32_t old_page;
    uint32_t next_page;
    uint32_t new_generation;
    Job* j;
    Result r;

    if (!s->pending.active) return R_OK;
    old_page = s->pending.consumed_page;
    next_page = s->pending.next_page;

    if (old_page >= PAGE_COUNT || next_page >= PAGE_COUNT || old_page == next_page)
        return R_INVALID;
    if (s->absolute_cursor != s->pending.absolute_after_consume)
        return R_INVALID;

    new_generation = s->page[old_page].generation + 1U;
    r = admit(s, J_REFILL, old_page, new_generation, 0U, 0U, &j);
    if (r != R_OK) return r;

    /* Commit generation, page invalidation, and logical page switch before the
     * worker is allowed to enter the job body.
     */
    s->page[old_page].generation = new_generation;
    s->page[old_page].valid = 0;
    s->page[old_page].frames = 0U;
    s->current_page = next_page;
    s->relative_cursor = s->pending.next_cursor;
    s->pending.active = 0;

    return publish(j);
}

static Result map_page(Stream* s, uint32_t* available)
{
    Page* p;
    uint64_t remaining;
    Result r;

    if (available == NULL) return R_INVALID;
    *available = 0U;

    if (s->state == S_FAILED || s->state == S_FAILED_READ || s->state == S_FAILED_MAP)
        return R_FAILED;
    if (s->state == S_CLOSING || s->state == S_CLEANED) return R_CLOSED;
    if (s->state != S_READY) return R_BUSY;

    if (s->pending.active) {
        r = retry_transition(s);
        if (r != R_OK) return r;
    }

    p = &s->page[s->current_page];
    if (!p->valid) return R_BUSY;
    if (s->relative_cursor > (uint64_t)p->frames) return R_INVALID;
    remaining = (uint64_t)p->frames - s->relative_cursor;
    if (remaining == 0U || remaining > UINT32_MAX) return R_BUSY;

    s->lease.active = 1;
    s->lease.page = s->current_page;
    s->lease.generation = p->generation;
    s->lease.cursor = s->relative_cursor;
    s->lease.maximum = (uint32_t)remaining;
    s->state = S_MAP;
    *available = (uint32_t)remaining;
    return R_OK;
}

static Result unmap_page(Stream* s, uint32_t consumed)
{
    uint32_t page_index;
    uint64_t new_relative;
    uint64_t new_absolute;
    Page* p;
    int failed_mapping;

    if ((s->state != S_MAP && s->state != S_FAILED_MAP) || !s->lease.active)
        return R_INVALID;
    if (consumed > s->lease.maximum) return R_INVALID; /* lease stays active */

    page_index = s->lease.page;
    if (page_index >= PAGE_COUNT) return R_INVALID;
    p = &s->page[page_index];

    if (p->generation != s->lease.generation ||
        s->current_page != page_index ||
        s->relative_cursor != s->lease.cursor) return R_INVALID;

    if (UINT64_MAX - s->absolute_cursor < (uint64_t)consumed ||
        UINT64_MAX - s->relative_cursor < (uint64_t)consumed) return R_OVERFLOW;

    new_relative = s->relative_cursor + (uint64_t)consumed;
    new_absolute = s->absolute_cursor + (uint64_t)consumed;
    if (new_relative > (uint64_t)p->frames) return R_INVALID;

    failed_mapping = (s->state == S_FAILED_MAP);
    s->relative_cursor = new_relative;
    s->absolute_cursor = new_absolute;
    s->lease.active = 0;

    if (failed_mapping) {
        s->pending.active = 0;
        s->state = S_FAILED;
        return R_FAILED;
    }

    s->state = S_READY;
    if (consumed != 0U && new_relative == (uint64_t)p->frames) {
        s->pending.active = 1;
        s->pending.consumed_page = page_index;
        s->pending.next_page = (page_index + 1U) % PAGE_COUNT;
        s->pending.next_cursor = 0U;
        s->pending.absolute_after_consume = new_absolute;
    }

    /* Consumption succeeds independently of refill admission. A failed post
     * leaves a durable transition for the next map/feeder pump.
     */
    if (s->pending.active) (void)retry_transition(s);
    return R_OK;
}

static Result seek_submit(Stream* s, uint64_t target)
{
    uint32_t gen0;
    uint32_t gen1;
    Job* j;
    Result r;

    if (s->state == S_FAILED) return R_FAILED;
    if (s->state == S_CLOSING || s->state == S_CLEANED) return R_CLOSED;
    if (s->state != S_READY) return R_BUSY;

    gen0 = s->page[0].generation + 1U;
    gen1 = s->page[1].generation + 1U;
    r = admit(s, J_SEEK, 0U, 0U, gen0, gen1, &j);
    if (r != R_OK) return r;

    /* Seek supersedes a pending, unsubmitted refill only after admission. */
    s->state = S_SEEK;
    s->pending.active = 0;
    s->page[0].generation = gen0;
    s->page[1].generation = gen1;
    s->page[0].valid = 0;
    s->page[1].valid = 0;
    s->page[0].frames = 0U;
    s->page[1].frames = 0U;
    s->current_page = 0U;
    s->relative_cursor = 0U;
    s->absolute_cursor = target;

    return publish(j);
}

static Result finish_refill(Stream* s, Job* j, int success, uint32_t frames)
{
    Result r;

    if (j == NULL || j->type != J_REFILL || !j->started || j->retired ||
        j->page >= PAGE_COUNT) return R_INVALID;

    if (s->state != S_CLOSING && s->state != S_CLEANED &&
        s->state != S_FAILED && s->state != S_FAILED_READ &&
        s->state != S_FAILED_MAP &&
        s->page[j->page].generation == j->expected_generation) {
        if (!success || frames > s->page_capacity) {
            fail_stream(s);
        } else {
            s->page[j->page].frames = frames;
            s->page[j->page].valid = (frames != 0U);
        }
    } /* stale-generation and closing jobs retire without publication */

    r = retire(s, j);
    if (r != R_OK) return r;
    cleanup_if_drained(s);
    return R_OK;
}

static Result finish_seek(Stream* s, Job* j, int success)
{
    Result r;
    int current;

    if (j == NULL || j->type != J_SEEK || !j->started || j->retired)
        return R_INVALID;

    current = (s->page[0].generation == j->expected_generation_pair[0] &&
               s->page[1].generation == j->expected_generation_pair[1]);

    if (s->state == S_SEEK && current) {
        if (!success) {
            fail_stream(s);
        } else {
            s->page[0].frames = s->page_capacity;
            s->page[1].frames = s->page_capacity;
            s->page[0].valid = 1;
            s->page[1].valid = 1;
            s->current_page = 0U;
            s->relative_cursor = 0U;
            s->state = S_READY;
        }
    }

    r = retire(s, j);
    if (r != R_OK) return r;
    cleanup_if_drained(s);
    return R_OK;
}

static Result begin_read(Stream* s)
{
    if (s->state == S_READY && !s->pending.active) {
        s->state = S_READ;
        return R_OK;
    }
    if (s->state == S_FAILED || s->state == S_FAILED_READ ||
        s->state == S_FAILED_MAP) return R_FAILED;
    if (s->state == S_CLOSING || s->state == S_CLEANED) return R_CLOSED;
    return R_BUSY;
}

static Result end_read(Stream* s)
{
    if (s->state == S_READ) {
        s->state = S_READY;
        return R_OK;
    }
    if (s->state == S_FAILED_READ) {
        s->state = S_FAILED;
        return R_FAILED;
    }
    return R_INVALID;
}

static Result uninit_stream(Stream* s)
{
    if (s->state == S_READ || s->state == S_MAP ||
        s->state == S_FAILED_READ || s->state == S_FAILED_MAP) return R_BUSY;
    if (s->state == S_CLEANED) return R_OK;
    if (s->state == S_CLOSING) return R_BUSY;
    if (s->state != S_READY && s->state != S_SEEK && s->state != S_FAILED)
        return R_INVALID;

    s->state = S_CLOSING;
    s->pending.active = 0;
    s->page[0].generation += 1U;
    s->page[1].generation += 1U;
    cleanup_if_drained(s);
    return R_OK;
}

/* ---------- deterministic scenarios ---------- */

static int test_mapping_lease(void)
{
    Stream s;
    uint32_t available = 0U;
    init_stream(&s, 4U);

    CHECK(map_page(&s, &available) == R_OK && available == 4U);
    CHECK(map_page(&s, &available) == R_BUSY);
    CHECK(seek_submit(&s, 90U) == R_BUSY);
    CHECK(uninit_stream(&s) == R_BUSY);
    CHECK(unmap_page(&s, 5U) == R_INVALID && s.lease.active);
    CHECK(unmap_page(&s, 2U) == R_OK);
    CHECK(s.absolute_cursor == 2U && s.relative_cursor == 2U);
    CHECK(unmap_page(&s, 0U) == R_INVALID);
    CHECK(map_page(&s, &available) == R_OK && available == 2U);
    CHECK(unmap_page(&s, 0U) == R_OK);
    CHECK(s.absolute_cursor == 2U && !s.pending.active);
    return 1;
}

static int test_post_failure_is_durable_and_retry_does_not_reconsume(void)
{
    Stream s;
    uint32_t available = 0U;
    uint32_t generation;
    uint64_t absolute;
    init_stream(&s, 4U);
    s.fail_posts = 2U;
    generation = s.page[0].generation;

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    absolute = s.absolute_cursor;
    CHECK(absolute == 4U && s.pending.active);
    CHECK(s.current_page == 0U && s.relative_cursor == 4U);
    CHECK(s.page[0].generation == generation && s.page[0].valid);
    CHECK(s.next_ticket == 0U && s.execution_pointer == 0U);

    CHECK(map_page(&s, &available) == R_BUSY);
    CHECK(s.pending.active && s.absolute_cursor == absolute);
    CHECK(s.page[0].generation == generation && s.next_ticket == 0U);

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(s.absolute_cursor == absolute && !s.pending.active);
    CHECK(s.current_page == 1U && s.relative_cursor == 0U);
    CHECK(s.page[0].generation == generation + 1U && !s.page[0].valid);
    CHECK(s.next_ticket == 1U && s.execution_pointer == 0U);
    CHECK(unmap_page(&s, 0U) == R_OK);
    return 1;
}

static int test_seek_failure_preserves_pending_then_acceptance_supersedes(void)
{
    Stream s;
    uint32_t available = 0U;
    uint32_t g0;
    uint32_t g1;
    uint64_t absolute;
    init_stream(&s, 4U);
    s.fail_posts = 1U;

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    CHECK(s.pending.active);
    s.fail_posts = 1U;
    g0 = s.page[0].generation;
    g1 = s.page[1].generation;
    absolute = s.absolute_cursor;

    CHECK(seek_submit(&s, 100U) == R_BUSY);
    CHECK(s.state == S_READY && s.pending.active);
    CHECK(s.page[0].generation == g0 && s.page[1].generation == g1);
    CHECK(s.absolute_cursor == absolute && s.next_ticket == 0U);

    CHECK(seek_submit(&s, 100U) == R_OK);
    CHECK(s.state == S_SEEK && !s.pending.active);
    CHECK(s.absolute_cursor == 100U);
    CHECK(s.page[0].generation == g0 + 1U && s.page[1].generation == g1 + 1U);
    CHECK(!s.page[0].valid && !s.page[1].valid);
    return 1;
}

static int test_stale_worker_after_seek_and_exact_retirement(void)
{
    Stream s;
    uint32_t available = 0U;
    Job* refill;
    Job* seek;
    init_stream(&s, 4U);

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    refill = find_job(&s, 0U);
    CHECK(refill != NULL && worker_start(&s, refill) == R_OK);

    CHECK(seek_submit(&s, 80U) == R_OK);
    seek = find_job(&s, 1U);
    CHECK(seek != NULL && worker_start(&s, seek) == R_BUSY);
    CHECK(finish_refill(&s, refill, 1, 4U) == R_OK);
    CHECK(refill->retired && s.execution_pointer == 1U);
    CHECK(s.page[0].generation != refill->expected_generation);
    CHECK(!s.page[0].valid && s.state == S_SEEK);

    CHECK(worker_start(&s, seek) == R_OK);
    CHECK(finish_seek(&s, seek, 1) == R_OK);
    CHECK(s.state == S_READY && s.page[0].valid && s.page[1].valid);
    CHECK(s.execution_pointer == 2U && s.next_ticket == 2U);
    CHECK(s.retired_count == 2U);
    CHECK(finish_seek(&s, seek, 1) == R_INVALID);
    CHECK(s.execution_pointer == 2U);
    return 1;
}

static int test_worker_commit_before_seek_is_invalidated_by_seek(void)
{
    Stream s;
    uint32_t available = 0U;
    Job* refill;
    Job* seek;
    uint32_t old_generation;
    init_stream(&s, 4U);

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    refill = find_job(&s, 0U);
    CHECK(refill != NULL && worker_start(&s, refill) == R_OK);
    CHECK(finish_refill(&s, refill, 1, 4U) == R_OK);
    CHECK(s.page[0].valid);
    old_generation = s.page[0].generation;

    CHECK(seek_submit(&s, 55U) == R_OK);
    CHECK(s.page[0].generation > old_generation && !s.page[0].valid);
    CHECK(!s.page[1].valid && s.state == S_SEEK);
    seek = find_job(&s, 1U);
    CHECK(seek != NULL && worker_start(&s, seek) == R_OK);
    CHECK(finish_seek(&s, seek, 1) == R_OK);
    CHECK(s.state == S_READY && s.page[0].valid && s.page[1].valid);
    CHECK(s.absolute_cursor == 55U && s.execution_pointer == 2U);
    return 1;
}

static int test_close_supersedes_accepted_seek_without_resurrection(void)
{
    Stream s;
    Job* seek;
    init_stream(&s, 4U);

    CHECK(seek_submit(&s, 700U) == R_OK);
    seek = find_job(&s, 0U);
    CHECK(seek != NULL && s.state == S_SEEK);
    CHECK(uninit_stream(&s) == R_OK && s.state == S_CLOSING);
    CHECK(!s.page[0].valid && !s.page[1].valid);
    CHECK(worker_start(&s, seek) == R_OK);
    CHECK(finish_seek(&s, seek, 1) == R_OK);
    CHECK(s.state == S_CLEANED && !s.page[0].valid && !s.page[1].valid);
    CHECK(s.execution_pointer == 1U && s.next_ticket == 1U);
    return 1;
}

static int test_publication_barrier_and_fifo_ticket_order(void)
{
    Stream s;
    Job* first = NULL;
    Job* second = NULL;
    init_stream(&s, 4U);

    CHECK(admit(&s, J_REFILL, 0U, 2U, 0U, 0U, &first) == R_OK);
    CHECK(first != NULL && !first->published);
    CHECK(worker_start(&s, first) == R_BUSY);
    s.page[0].generation = 2U;
    s.page[0].valid = 0;
    CHECK(publish(first) == R_OK && worker_start(&s, first) == R_OK);

    CHECK(admit(&s, J_REFILL, 1U, 2U, 0U, 0U, &second) == R_OK);
    CHECK(publish(second) == R_OK);
    CHECK(worker_start(&s, second) == R_BUSY);
    CHECK(finish_refill(&s, first, 1, 4U) == R_OK);
    CHECK(worker_start(&s, second) == R_OK);
    CHECK(finish_refill(&s, second, 1, 4U) == R_OK);
    CHECK(s.execution_pointer == 2U && s.retired_count == 2U);
    return 1;
}

static int test_two_page_pipeline_accepts_second_refill_while_page_zero_fills(void)
{
    Stream s;
    uint32_t available = 0U;
    Job* page0;
    Job* page1;
    init_stream(&s, 4U);

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    CHECK(s.current_page == 1U && !s.page[0].valid);

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    CHECK(s.current_page == 0U && !s.page[0].valid);
    CHECK(s.next_ticket == 2U);
    page0 = find_job(&s, 0U);
    page1 = find_job(&s, 1U);
    CHECK(page0 != NULL && page1 != NULL);
    CHECK(page0->page == 0U && page1->page == 1U);
    CHECK(worker_start(&s, page1) == R_BUSY);
    CHECK(map_page(&s, &available) == R_BUSY);

    CHECK(worker_start(&s, page0) == R_OK);
    CHECK(finish_refill(&s, page0, 1, 4U) == R_OK);
    CHECK(map_page(&s, &available) == R_OK);
    CHECK(worker_start(&s, page1) == R_OK);
    CHECK(finish_refill(&s, page1, 1, 4U) == R_OK);
    CHECK(s.page[1].valid && s.execution_pointer == 2U);
    CHECK(unmap_page(&s, 0U) == R_OK);
    return 1;
}

static int test_stale_error_ignored_but_current_error_fails_stream(void)
{
    Stream s;
    uint32_t available = 0U;
    Job* refill;
    Job* seek;
    init_stream(&s, 4U);

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    refill = find_job(&s, 0U);
    CHECK(refill != NULL && worker_start(&s, refill) == R_OK);
    CHECK(seek_submit(&s, 40U) == R_OK);
    CHECK(finish_refill(&s, refill, 0, 0U) == R_OK);
    CHECK(s.state == S_SEEK); /* stale failure does not poison new generation */

    seek = find_job(&s, 1U);
    CHECK(seek != NULL && worker_start(&s, seek) == R_OK);
    CHECK(finish_seek(&s, seek, 0) == R_OK);
    CHECK(s.state == S_FAILED && s.execution_pointer == 2U);
    CHECK(uninit_stream(&s) == R_OK && s.state == S_CLEANED);
    return 1;
}

static int test_failure_does_not_discard_active_mapping_lease(void)
{
    Stream s;
    uint32_t available = 0U;
    Job* refill;
    init_stream(&s, 4U);

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    refill = find_job(&s, 0U);
    CHECK(refill != NULL && worker_start(&s, refill) == R_OK);

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(finish_refill(&s, refill, 0, 0U) == R_OK);
    CHECK(s.state == S_FAILED_MAP && s.lease.active);
    CHECK(map_page(&s, &available) == R_FAILED);
    CHECK(uninit_stream(&s) == R_BUSY);
    CHECK(unmap_page(&s, 1U) == R_FAILED);
    CHECK(!s.lease.active && s.state == S_FAILED);
    CHECK(s.absolute_cursor == 5U);
    return 1;
}

static int test_close_invalidates_queued_and_inflight_jobs_then_drains(void)
{
    Stream s;
    uint32_t available = 0U;
    Job* started_job;
    Job* queued_job;
    init_stream(&s, 4U);

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    started_job = find_job(&s, 0U);
    queued_job = find_job(&s, 1U);
    CHECK(started_job != NULL && queued_job != NULL);
    CHECK(worker_start(&s, started_job) == R_OK);

    CHECK(uninit_stream(&s) == R_OK && s.state == S_CLOSING);
    CHECK(s.execution_pointer == 0U && s.next_ticket == 2U);
    CHECK(finish_refill(&s, started_job, 1, 4U) == R_OK);
    CHECK(s.execution_pointer == 1U && s.state == S_CLOSING);
    CHECK(worker_start(&s, queued_job) == R_OK); /* accepted before close */
    CHECK(finish_refill(&s, queued_job, 1, 4U) == R_OK);
    CHECK(s.execution_pointer == 2U && s.state == S_CLEANED);
    CHECK(!s.page[0].valid && !s.page[1].valid);
    return 1;
}

static int test_uninit_rejects_active_reader_and_cancels_unsubmitted_work(void)
{
    Stream s;
    uint32_t available = 0U;
    init_stream(&s, 4U);

    CHECK(begin_read(&s) == R_OK);
    CHECK(map_page(&s, &available) == R_BUSY);
    CHECK(seek_submit(&s, 12U) == R_BUSY);
    CHECK(uninit_stream(&s) == R_BUSY && s.state == S_READ);
    CHECK(end_read(&s) == R_OK);

    s.fail_posts = 1U;
    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK && s.pending.active);
    CHECK(s.next_ticket == 0U);
    CHECK(uninit_stream(&s) == R_OK);
    CHECK(s.state == S_CLEANED && !s.pending.active);
    CHECK(s.next_ticket == s.execution_pointer);
    return 1;
}

static int test_32bit_generation_wrap_rejects_stale_worker(void)
{
    Stream s;
    uint32_t available = 0U;
    Job* refill;
    Job* seek;
    init_stream(&s, 4U);

    /* Refill advances generation to UINT32_MAX. Seek then wraps it to zero
     * while the old refill is still accepted but not yet retired.
     */
    s.page[0].generation = UINT32_MAX - 1U;
    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    refill = find_job(&s, 0U);
    CHECK(refill != NULL);
    CHECK(refill->expected_generation == UINT32_MAX);
    CHECK(worker_start(&s, refill) == R_OK);

    CHECK(seek_submit(&s, 777U) == R_OK);
    seek = find_job(&s, 1U);
    CHECK(seek != NULL);
    CHECK(s.page[0].generation == 0U);
    CHECK(seek->expected_generation_pair[0] == 0U);
    CHECK(worker_start(&s, seek) == R_BUSY);

    CHECK(finish_refill(&s, refill, 1, 4U) == R_OK);
    CHECK(refill->retired && !s.page[0].valid);
    CHECK(s.page[0].generation == 0U);
    CHECK(worker_start(&s, seek) == R_OK);
    CHECK(finish_seek(&s, seek, 1) == R_OK);
    CHECK(s.state == S_READY && s.page[0].valid && s.page[1].valid);
    CHECK(s.execution_pointer == 2U && s.next_ticket == 2U);
    return 1;
}

static int test_32bit_ticket_wrap_preserves_fifo(void)
{
    Stream s;
    Job* last;
    Job* wrapped;
    init_stream(&s, 4U);
    s.next_ticket = UINT32_MAX;
    s.execution_pointer = UINT32_MAX;

    CHECK(admit(&s, J_REFILL, 0U, 2U, 0U, 0U, &last) == R_OK);
    CHECK(last != NULL && last->ticket == UINT32_MAX);
    CHECK(publish(last) == R_OK);
    CHECK(worker_start(&s, last) == R_OK);

    CHECK(admit(&s, J_REFILL, 1U, 2U, 0U, 0U, &wrapped) == R_OK);
    CHECK(wrapped != NULL && wrapped->ticket == 0U);
    CHECK(s.next_ticket == 1U);
    CHECK(publish(wrapped) == R_OK);
    CHECK(worker_start(&s, wrapped) == R_BUSY);

    CHECK(retire(&s, last) == R_OK);
    CHECK(s.execution_pointer == 0U);
    CHECK(worker_start(&s, wrapped) == R_OK);
    CHECK(retire(&s, wrapped) == R_OK);
    CHECK(s.execution_pointer == 1U);
    CHECK(s.retired_count == 2U);
    CHECK(retire(&s, wrapped) == R_INVALID);
    CHECK(s.execution_pointer == 1U);
    return 1;
}

static int test_queue_capacity_failure_leaves_no_ticket_gap(void)
{
    Stream s;
    Job* j = NULL;
    uint32_t i;
    init_stream(&s, 4U);

    for (i = 0; i < JOB_CAPACITY; ++i) {
        CHECK(admit(&s, J_REFILL, 0U, 2U + i, 0U, 0U, &j) == R_OK);
        CHECK(j != NULL && publish(j) == R_OK);
    }
    CHECK(s.next_ticket == JOB_CAPACITY && s.job_count == JOB_CAPACITY);
    CHECK(admit(&s, J_REFILL, 1U, 99U, 0U, 0U, &j) == R_BUSY);
    CHECK(j == NULL && s.next_ticket == JOB_CAPACITY);
    CHECK(s.execution_pointer == 0U);
    return 1;
}

static int test_worker_failure_during_read_does_not_reopen_stream(void)
{
    Stream s;
    uint32_t available = 0U;
    Job* refill;
    init_stream(&s, 4U);

    CHECK(map_page(&s, &available) == R_OK);
    CHECK(unmap_page(&s, 4U) == R_OK);
    refill = find_job(&s, 0U);
    CHECK(refill != NULL && worker_start(&s, refill) == R_OK);

    CHECK(begin_read(&s) == R_OK);
    CHECK(finish_refill(&s, refill, 0, 0U) == R_OK);
    CHECK(s.state == S_FAILED_READ);
    CHECK(end_read(&s) == R_FAILED && s.state == S_FAILED);
    CHECK(begin_read(&s) == R_FAILED);
    CHECK(uninit_stream(&s) == R_OK && s.state == S_CLEANED);
    return 1;
}

int main(void)
{
    struct Test { const char* name; int (*run)(void); };
    static const struct Test tests[] = {
        {"mapping lease", test_mapping_lease},
        {"durable transition and retry", test_post_failure_is_durable_and_retry_does_not_reconsume},
        {"seek admission and pending supersession", test_seek_failure_preserves_pending_then_acceptance_supersedes},
        {"stale worker and exact ticket retirement", test_stale_worker_after_seek_and_exact_retirement},
        {"worker commit before seek is invalidated", test_worker_commit_before_seek_is_invalidated_by_seek},
        {"close supersedes accepted seek", test_close_supersedes_accepted_seek_without_resurrection},
        {"publication barrier and FIFO", test_publication_barrier_and_fifo_ticket_order},
        {"two-page refill pipeline", test_two_page_pipeline_accepts_second_refill_while_page_zero_fills},
        {"stale/current worker errors", test_stale_error_ignored_but_current_error_fails_stream},
        {"failure with active mapping lease", test_failure_does_not_discard_active_mapping_lease},
        {"close and drain", test_close_invalidates_queued_and_inflight_jobs_then_drains},
        {"reader exclusion and close cancellation", test_uninit_rejects_active_reader_and_cancels_unsubmitted_work},
        {"32-bit generation wrap rejects stale worker", test_32bit_generation_wrap_rejects_stale_worker},
        {"32-bit ticket wrap preserves FIFO", test_32bit_ticket_wrap_preserves_fifo},
        {"queue capacity rollback", test_queue_capacity_failure_leaves_no_ticket_gap},
        {"failure during read", test_worker_failure_during_read_does_not_reopen_stream}
    };
    size_t i;

    for (i = 0; i < sizeof(tests) / sizeof(tests[0]); ++i) {
        if (!tests[i].run()) {
            (void)fprintf(stderr, "FAILED: %s\n", tests[i].name);
            return EXIT_FAILURE;
        }
        (void)printf("PASS: %s\n", tests[i].name);
    }

    (void)printf("PASS: %u checks across %zu deterministic scenarios\n",
                 (unsigned int)checks, sizeof(tests) / sizeof(tests[0]));
    return (failures == 0U) ? EXIT_SUCCESS : EXIT_FAILURE;
}
