/*
 * POSIX-threaded protocol harness for Resource Manager Data Stream lifecycle.
 *
 * This is an executable concurrency model, not a miniaudio integration test.
 * It uses real pthread workers, mutex/condition synchronization, and explicit
 * pause points to force selected worker/control interleavings. Decoder work is
 * represented by a small unlocked interval; actual VFS/decoder integration
 * and miniaudio's own atomic primitives require separate tests.
 */
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <inttypes.h>
#include <pthread.h>
#include <sched.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PAGE_COUNT 2U
#define MAX_JOBS 2048U
#define WAIT_SECONDS 5

typedef enum { ST_READY, ST_READ_ACTIVE, ST_SEEK_PENDING, ST_CLOSING, ST_FAILED, ST_CLEANED } State;
typedef enum { JOB_REFILL, JOB_SEEK } JobType;
typedef enum { RES_OK, RES_BUSY, RES_CLOSED, RES_FAILED, RES_END, RES_INVALID } Result;

typedef struct {
    uint32_t generation;
    uint32_t frames;
    int valid;
} Page;

typedef struct {
    int used;
    int published;
    int started;
    int decode_complete;
    int paused;
    int resume;
    int retired;
    int published_result;
    uint32_t ticket;
    JobType type;
    uint32_t page;
    uint32_t expected_generation;
    uint32_t expected_pair[PAGE_COUNT];
    uint32_t output_frames;
    int output_eof;
    uint64_t seek_target;
} Job;

typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t changed;
    pthread_t workers[2];
    uint32_t worker_count;
    int stop;
    State state;
    Page pages[PAGE_COUNT];
    uint32_t page_capacity;
    uint32_t current_page;
    uint64_t absolute_cursor;
    uint64_t relative_cursor;
    int reader_active;
    int decoder_at_end;
    uint32_t eof_generation;
    uint32_t next_ticket;
    uint32_t execution_pointer;
    uint64_t retired_count;
    uint64_t stale_publications;
    uint64_t cleanup_count;
    uint32_t pause_ticket;
    int pause_enabled;
    Job jobs[MAX_JOBS];
    size_t job_count;
} Stream;

static unsigned long g_checks;
static unsigned long g_scenarios;

#define CHECK(expr) do { \
    ++g_checks; \
    if (!(expr)) { \
        (void)fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static struct timespec deadline_after_seconds(time_t seconds)
{
    struct timespec ts;
    (void)clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += seconds;
    return ts;
}

static Job* find_job_locked(Stream* s, uint32_t ticket)
{
    size_t i;
    for (i = 0; i < s->job_count; ++i) {
        if (s->jobs[i].used && s->jobs[i].ticket == ticket) return &s->jobs[i];
    }
    return NULL;
}

static void cleanup_if_drained_locked(Stream* s)
{
    if (s->state == ST_CLOSING && s->execution_pointer == s->next_ticket) {
        s->pages[0].valid = 0;
        s->pages[1].valid = 0;
        s->state = ST_CLEANED;
        ++s->cleanup_count;
    }
}

static void retire_locked(Stream* s, Job* job)
{
    if (job->retired || !job->started || job->ticket != s->execution_pointer) {
        (void)fprintf(stderr, "worker invariant: invalid ticket retirement\n");
        abort();
    }
    job->retired = 1;
    ++s->execution_pointer;
    ++s->retired_count;
    cleanup_if_drained_locked(s);
    (void)pthread_cond_broadcast(&s->changed);
}

static void process_job_locked(Stream* s, Job* job)
{
    if (!job->published || !job->started || !job->decode_complete || job->retired) {
        (void)fprintf(stderr, "worker invariant: job entered publication prematurely\n");
        abort();
    }

    if (job->type == JOB_REFILL) {
        if (s->state != ST_CLOSING && s->state != ST_CLEANED &&
            s->state != ST_FAILED &&
            s->pages[job->page].generation == job->expected_generation) {
            if (job->output_frames > s->page_capacity) {
                s->state = ST_FAILED;
                s->pages[job->page].valid = 0;
            } else {
                s->pages[job->page].frames = job->output_frames;
                s->pages[job->page].valid = (job->output_frames != 0U);
                if (job->output_eof) {
                    s->decoder_at_end = 1;
                    s->eof_generation = job->expected_generation;
                }
                job->published_result = 1;
            }
        } else {
            ++s->stale_publications;
        }
    } else {
        if (s->state == ST_SEEK_PENDING &&
            s->pages[0].generation == job->expected_pair[0] &&
            s->pages[1].generation == job->expected_pair[1]) {
            s->absolute_cursor = job->seek_target;
            s->relative_cursor = 0U;
            s->current_page = 0U;
            s->pages[0].frames = s->page_capacity;
            s->pages[1].frames = s->page_capacity;
            s->pages[0].valid = 1;
            s->pages[1].valid = 1;
            s->decoder_at_end = 0;
            s->eof_generation = 0U;
            s->state = ST_READY;
            job->published_result = 1;
        } else {
            ++s->stale_publications;
        }
    }

    retire_locked(s, job);
}

static void* worker_main(void* user_data)
{
    Stream* s = (Stream*)user_data;

    for (;;) {
        Job* job;
        uint32_t ticket;

        (void)pthread_mutex_lock(&s->mutex);
        for (;;) {
            if (s->stop) {
                (void)pthread_mutex_unlock(&s->mutex);
                return NULL;
            }
            job = find_job_locked(s, s->execution_pointer);
            if (job != NULL && job->published && !job->started) break;
            (void)pthread_cond_wait(&s->changed, &s->mutex);
        }

        job->started = 1;
        ticket = job->ticket;
        (void)pthread_cond_broadcast(&s->changed);

        /* Stand-in for decoder/VFS work: deliberately outside stream lock. */
        (void)pthread_mutex_unlock(&s->mutex);
        (void)sched_yield();
        (void)pthread_mutex_lock(&s->mutex);
        job = find_job_locked(s, ticket);
        if (job == NULL || !job->started || job->retired) abort();
        job->decode_complete = 1;

        if (s->pause_enabled && s->pause_ticket == ticket) {
            struct timespec deadline = deadline_after_seconds(WAIT_SECONDS);
            job->paused = 1;
            (void)pthread_cond_broadcast(&s->changed);
            while (!job->resume && !s->stop) {
                int waited = pthread_cond_timedwait(&s->changed, &s->mutex, &deadline);
                if (waited == ETIMEDOUT) {
                    (void)fprintf(stderr, "timeout while worker paused at ticket %" PRIu32 "\n", ticket);
                    abort();
                }
                if (waited != 0) abort();
            }
            job->paused = 0;
            s->pause_enabled = 0;
        }

        process_job_locked(s, job);
        (void)pthread_mutex_unlock(&s->mutex);
    }
}

static void stream_init(Stream* s, uint32_t workers, uint32_t page_capacity)
{
    uint32_t i;
    (void)memset(s, 0, sizeof(*s));
    CHECK(pthread_mutex_init(&s->mutex, NULL) == 0);
    CHECK(pthread_cond_init(&s->changed, NULL) == 0);
    s->state = ST_READY;
    s->worker_count = workers;
    s->page_capacity = page_capacity;
    s->pages[0].generation = 1U;
    s->pages[1].generation = 1U;
    s->pages[0].frames = page_capacity;
    s->pages[1].frames = page_capacity;
    s->pages[0].valid = 1;
    s->pages[1].valid = 1;
    for (i = 0; i < workers; ++i) {
        CHECK(pthread_create(&s->workers[i], NULL, worker_main, s) == 0);
    }
}

static void stream_stop(Stream* s)
{
    uint32_t i;
    (void)pthread_mutex_lock(&s->mutex);
    s->stop = 1;
    (void)pthread_cond_broadcast(&s->changed);
    (void)pthread_mutex_unlock(&s->mutex);
    for (i = 0; i < s->worker_count; ++i) CHECK(pthread_join(s->workers[i], NULL) == 0);
    CHECK(pthread_cond_destroy(&s->changed) == 0);
    CHECK(pthread_mutex_destroy(&s->mutex) == 0);
}

static void pause_ticket(Stream* s, uint32_t ticket)
{
    (void)pthread_mutex_lock(&s->mutex);
    s->pause_ticket = ticket;
    s->pause_enabled = 1;
    (void)pthread_mutex_unlock(&s->mutex);
}

static void wait_ticket_paused(Stream* s, uint32_t ticket)
{
    struct timespec deadline = deadline_after_seconds(WAIT_SECONDS);
    (void)pthread_mutex_lock(&s->mutex);
    for (;;) {
        Job* job = find_job_locked(s, ticket);
        int waited;
        if (job == NULL) abort();
        if (job->paused) break;
        waited = pthread_cond_timedwait(&s->changed, &s->mutex, &deadline);
        if (waited != 0) {
            (void)fprintf(stderr, "timed out waiting for ticket pause\n");
            abort();
        }
    }
    (void)pthread_mutex_unlock(&s->mutex);
}

static void resume_ticket(Stream* s, uint32_t ticket)
{
    (void)pthread_mutex_lock(&s->mutex);
    Job* job = find_job_locked(s, ticket);
    CHECK(job != NULL && job->paused && !job->retired);
    job->resume = 1;
    (void)pthread_cond_broadcast(&s->changed);
    (void)pthread_mutex_unlock(&s->mutex);
}

static uint32_t submit_refill(Stream* s, uint32_t page, uint32_t frames, int eof)
{
    Job* job;
    uint32_t ticket;
    (void)pthread_mutex_lock(&s->mutex);
    CHECK(s->state == ST_READY && !s->reader_active && page < PAGE_COUNT);
    CHECK(s->job_count < MAX_JOBS);
    ticket = s->next_ticket++;
    s->pages[page].generation += 1U;
    s->pages[page].valid = 0;
    s->pages[page].frames = 0U;
    job = &s->jobs[s->job_count++];
    (void)memset(job, 0, sizeof(*job));
    job->used = 1;
    job->ticket = ticket;
    job->type = JOB_REFILL;
    job->page = page;
    job->expected_generation = s->pages[page].generation;
    job->output_frames = frames;
    job->output_eof = eof;
    /* Producer metadata and publication become visible before mutex release. */
    job->published = 1;
    (void)pthread_cond_broadcast(&s->changed);
    (void)pthread_mutex_unlock(&s->mutex);
    return ticket;
}

static Result submit_seek(Stream* s, uint64_t target, uint32_t* out_ticket)
{
    Job* job;
    uint32_t ticket;
    Result result = RES_OK;

    (void)pthread_mutex_lock(&s->mutex);
    if (s->reader_active || s->state == ST_READ_ACTIVE || s->state == ST_SEEK_PENDING) {
        result = RES_BUSY;
    } else if (s->state == ST_CLOSING || s->state == ST_CLEANED) {
        result = RES_CLOSED;
    } else if (s->state != ST_READY) {
        result = RES_FAILED;
    } else if (s->job_count >= MAX_JOBS) {
        result = RES_INVALID;
    } else {
        ticket = s->next_ticket++;
        s->pages[0].generation += 1U;
        s->pages[1].generation += 1U;
        s->pages[0].valid = 0;
        s->pages[1].valid = 0;
        s->pages[0].frames = 0U;
        s->pages[1].frames = 0U;
        s->decoder_at_end = 0;
        s->eof_generation = 0U;
        s->state = ST_SEEK_PENDING;
        job = &s->jobs[s->job_count++];
        (void)memset(job, 0, sizeof(*job));
        job->used = 1;
        job->ticket = ticket;
        job->type = JOB_SEEK;
        job->expected_pair[0] = s->pages[0].generation;
        job->expected_pair[1] = s->pages[1].generation;
        job->seek_target = target;
        job->published = 1;
        if (out_ticket != NULL) *out_ticket = ticket;
        (void)pthread_cond_broadcast(&s->changed);
    }
    (void)pthread_mutex_unlock(&s->mutex);
    return result;
}

static Result submit_close(Stream* s)
{
    Result result = RES_OK;
    (void)pthread_mutex_lock(&s->mutex);
    if (s->reader_active || s->state == ST_READ_ACTIVE) {
        result = RES_BUSY;
    } else if (s->state == ST_CLEANED) {
        result = RES_OK;
    } else if (s->state == ST_CLOSING) {
        result = RES_BUSY;
    } else if (s->state != ST_READY && s->state != ST_SEEK_PENDING && s->state != ST_FAILED) {
        result = RES_INVALID;
    } else {
        s->state = ST_CLOSING;
        s->pages[0].generation += 1U;
        s->pages[1].generation += 1U;
        s->pages[0].valid = 0;
        s->pages[1].valid = 0;
        s->decoder_at_end = 0;
        cleanup_if_drained_locked(s);
        (void)pthread_cond_broadcast(&s->changed);
    }
    (void)pthread_mutex_unlock(&s->mutex);
    return result;
}

static void wait_execution(Stream* s, uint32_t target)
{
    struct timespec deadline = deadline_after_seconds(WAIT_SECONDS);
    (void)pthread_mutex_lock(&s->mutex);
    while (s->execution_pointer != target) {
        int waited = pthread_cond_timedwait(&s->changed, &s->mutex, &deadline);
        if (waited != 0) {
            (void)fprintf(stderr, "timed out waiting for ticket retirement\n");
            abort();
        }
    }
    (void)pthread_mutex_unlock(&s->mutex);
}

static void assert_ticket_invariants(Stream* s)
{
    size_t i;
    uint64_t retired = 0U;
    (void)pthread_mutex_lock(&s->mutex);
    CHECK(s->job_count <= MAX_JOBS);
    for (i = 0; i < s->job_count; ++i) {
        if (s->jobs[i].retired) ++retired;
    }
    CHECK(retired <= s->job_count);
    CHECK((uint32_t)(s->next_ticket - s->execution_pointer) ==
          (uint32_t)(s->job_count - (size_t)retired));
    CHECK(retired == s->retired_count);
    (void)pthread_mutex_unlock(&s->mutex);
}

static void test_refill_vs_seek_stale_eof(void)
{
    Stream s;
    uint32_t seek_ticket = UINT32_MAX;
    uint32_t refill_ticket;
    stream_init(&s, 2U, 64U);
    (void)pthread_mutex_lock(&s.mutex);
    s.pages[0].generation = UINT32_MAX - 1U;
    (void)pthread_mutex_unlock(&s.mutex);
    pause_ticket(&s, 0U);
    refill_ticket = submit_refill(&s, 0U, 17U, 1);
    wait_ticket_paused(&s, refill_ticket);

    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.pages[0].generation == UINT32_MAX);
    CHECK(find_job_locked(&s, refill_ticket)->expected_generation == UINT32_MAX);
    (void)pthread_mutex_unlock(&s.mutex);

    CHECK(submit_seek(&s, 1200U, &seek_ticket) == RES_OK);
    CHECK(seek_ticket == 1U);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.pages[0].generation == 0U);
    (void)pthread_mutex_unlock(&s.mutex);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.state == ST_SEEK_PENDING);
    CHECK(!s.pages[0].valid && !s.pages[1].valid);
    CHECK(!s.decoder_at_end);
    CHECK(!find_job_locked(&s, seek_ticket)->started);
    (void)pthread_mutex_unlock(&s.mutex);

    resume_ticket(&s, refill_ticket);
    wait_execution(&s, 2U);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.state == ST_READY);
    CHECK(s.absolute_cursor == 1200U);
    CHECK(s.pages[0].valid && s.pages[1].valid);
    CHECK(!s.decoder_at_end && s.eof_generation == 0U);
    CHECK(find_job_locked(&s, 0U)->published_result == 0);
    CHECK(find_job_locked(&s, 1U)->published_result == 1);
    CHECK(s.stale_publications == 1U);
    (void)pthread_mutex_unlock(&s.mutex);
    assert_ticket_invariants(&s);
    ++g_scenarios;
    stream_stop(&s);
}

static void test_uninit_vs_paused_seek(void)
{
    Stream s;
    uint32_t seek_ticket = UINT32_MAX;
    stream_init(&s, 2U, 32U);
    pause_ticket(&s, 0U);
    CHECK(submit_seek(&s, 9876U, &seek_ticket) == RES_OK);
    CHECK(seek_ticket == 0U);
    wait_ticket_paused(&s, seek_ticket);

    CHECK(submit_close(&s) == RES_OK);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.state == ST_CLOSING);
    CHECK(!s.pages[0].valid && !s.pages[1].valid);
    (void)pthread_mutex_unlock(&s.mutex);

    resume_ticket(&s, seek_ticket);
    wait_execution(&s, 1U);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.state == ST_CLEANED);
    CHECK(!s.pages[0].valid && !s.pages[1].valid);
    CHECK(find_job_locked(&s, 0U)->published_result == 0);
    CHECK(s.cleanup_count == 1U);
    (void)pthread_mutex_unlock(&s.mutex);
    assert_ticket_invariants(&s);
    ++g_scenarios;
    stream_stop(&s);
}

static void test_uninit_with_accepted_job_queued(void)
{
    Stream s;
    uint32_t refill_ticket;
    uint32_t seek_ticket = UINT32_MAX;
    stream_init(&s, 2U, 32U);
    pause_ticket(&s, 0U);
    refill_ticket = submit_refill(&s, 0U, 32U, 0);
    wait_ticket_paused(&s, refill_ticket);
    CHECK(submit_seek(&s, 222U, &seek_ticket) == RES_OK);
    CHECK(seek_ticket == 1U);
    CHECK(submit_close(&s) == RES_OK);

    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.state == ST_CLOSING);
    CHECK(!find_job_locked(&s, seek_ticket)->started);
    (void)pthread_mutex_unlock(&s.mutex);

    resume_ticket(&s, refill_ticket);
    wait_execution(&s, 2U);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.state == ST_CLEANED);
    CHECK(s.execution_pointer == 2U && s.retired_count == 2U);
    CHECK(find_job_locked(&s, 0U)->published_result == 0);
    CHECK(find_job_locked(&s, 1U)->published_result == 0);
    CHECK(s.cleanup_count == 1U && s.stale_publications == 2U);
    CHECK(!s.pages[0].valid && !s.pages[1].valid);
    (void)pthread_mutex_unlock(&s.mutex);
    assert_ticket_invariants(&s);
    ++g_scenarios;
    stream_stop(&s);
}

static void test_worker_commit_then_seek_invalidates(void)
{
    Stream s;
    uint32_t refill_ticket;
    uint32_t seek_ticket = UINT32_MAX;
    stream_init(&s, 2U, 64U);

    refill_ticket = submit_refill(&s, 1U, 13U, 1);
    wait_execution(&s, refill_ticket + 1U);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.pages[1].valid && s.pages[1].frames == 13U);
    CHECK(s.decoder_at_end && s.eof_generation == s.pages[1].generation);
    (void)pthread_mutex_unlock(&s.mutex);

    pause_ticket(&s, 1U);
    CHECK(submit_seek(&s, 555U, &seek_ticket) == RES_OK);
    wait_ticket_paused(&s, seek_ticket);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(!s.pages[0].valid && !s.pages[1].valid);
    CHECK(!s.decoder_at_end && s.state == ST_SEEK_PENDING);
    (void)pthread_mutex_unlock(&s.mutex);
    resume_ticket(&s, seek_ticket);
    wait_execution(&s, seek_ticket + 1U);

    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.state == ST_READY && s.pages[0].valid && s.pages[1].valid);
    CHECK(s.absolute_cursor == 555U && !s.decoder_at_end);
    CHECK(find_job_locked(&s, refill_ticket)->published_result == 1);
    CHECK(find_job_locked(&s, seek_ticket)->published_result == 1);
    (void)pthread_mutex_unlock(&s.mutex);
    assert_ticket_invariants(&s);
    ++g_scenarios;
    stream_stop(&s);
}

typedef struct {
    Stream* stream;
    int started;
    int release;
    int done;
} ReaderArgs;

static void* reader_main(void* user_data)
{
    ReaderArgs* args = (ReaderArgs*)user_data;
    Stream* s = args->stream;
    (void)pthread_mutex_lock(&s->mutex);
    if (s->state == ST_READY && !s->reader_active) {
        s->reader_active = 1;
        s->state = ST_READ_ACTIVE;
        args->started = 1;
        (void)pthread_cond_broadcast(&s->changed);
        while (!args->release) (void)pthread_cond_wait(&s->changed, &s->mutex);
        s->reader_active = 0;
        s->state = ST_READY;
    }
    args->done = 1;
    (void)pthread_cond_broadcast(&s->changed);
    (void)pthread_mutex_unlock(&s->mutex);
    return NULL;
}

static void test_reader_gate_blocks_seek_and_close(void)
{
    Stream s;
    ReaderArgs args;
    pthread_t reader;
    uint32_t seek_ticket = UINT32_MAX;
    uint32_t generation0;

    stream_init(&s, 1U, 16U);
    (void)memset(&args, 0, sizeof(args));
    args.stream = &s;
    CHECK(pthread_create(&reader, NULL, reader_main, &args) == 0);

    (void)pthread_mutex_lock(&s.mutex);
    while (!args.started) (void)pthread_cond_wait(&s.changed, &s.mutex);
    generation0 = s.pages[0].generation;
    CHECK(s.state == ST_READ_ACTIVE && s.reader_active);
    (void)pthread_mutex_unlock(&s.mutex);

    CHECK(submit_seek(&s, 44U, &seek_ticket) == RES_BUSY);
    CHECK(submit_close(&s) == RES_BUSY);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.state == ST_READ_ACTIVE && s.pages[0].generation == generation0);
    CHECK(s.next_ticket == 0U && s.execution_pointer == 0U);
    args.release = 1;
    (void)pthread_cond_broadcast(&s.changed);
    while (!args.done) (void)pthread_cond_wait(&s.changed, &s.mutex);
    CHECK(s.state == ST_READY && !s.reader_active);
    (void)pthread_mutex_unlock(&s.mutex);
    CHECK(pthread_join(reader, NULL) == 0);

    CHECK(submit_seek(&s, 44U, &seek_ticket) == RES_OK);
    wait_execution(&s, seek_ticket + 1U);
    CHECK(submit_close(&s) == RES_OK);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.state == ST_CLEANED && s.execution_pointer == 1U);
    (void)pthread_mutex_unlock(&s.mutex);
    assert_ticket_invariants(&s);
    ++g_scenarios;
    stream_stop(&s);
}

static void test_zero_frame_eof_and_partial_page(void)
{
    Stream s;
    uint32_t ticket;
    stream_init(&s, 1U, 48U);

    ticket = submit_refill(&s, 0U, 11U, 1);
    wait_execution(&s, ticket + 1U);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.pages[0].valid && s.pages[0].frames == 11U);
    CHECK(s.decoder_at_end);
    CHECK(s.pages[0].frames <= s.page_capacity);
    (void)pthread_mutex_unlock(&s.mutex);

    assert_ticket_invariants(&s);
    CHECK(submit_close(&s) == RES_OK);
    stream_stop(&s);

    /* An independent empty stream reports EOF without a readable page. */
    stream_init(&s, 1U, 48U);
    ticket = submit_refill(&s, 1U, 0U, 1);
    wait_execution(&s, ticket + 1U);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(!s.pages[1].valid && s.pages[1].frames == 0U);
    CHECK(s.decoder_at_end);
    (void)pthread_mutex_unlock(&s.mutex);
    assert_ticket_invariants(&s);
    ++g_scenarios;
    CHECK(submit_close(&s) == RES_OK);
    stream_stop(&s);
}

static void test_ticket_sequence_wraps_under_two_workers(void)
{
    Stream s;
    uint32_t first;
    uint32_t second;
    stream_init(&s, 2U, 32U);
    (void)pthread_mutex_lock(&s.mutex);
    s.next_ticket = UINT32_MAX;
    s.execution_pointer = UINT32_MAX;
    (void)pthread_mutex_unlock(&s.mutex);

    first = submit_refill(&s, 0U, 32U, 0);
    second = submit_refill(&s, 1U, 32U, 0);
    CHECK(first == UINT32_MAX);
    CHECK(second == 0U);
    wait_execution(&s, 1U);

    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.next_ticket == 1U);
    CHECK(s.execution_pointer == 1U);
    CHECK(s.retired_count == 2U);
    CHECK(find_job_locked(&s, UINT32_MAX)->retired);
    CHECK(find_job_locked(&s, 0U)->retired);
    CHECK(s.pages[0].valid && s.pages[1].valid);
    (void)pthread_mutex_unlock(&s.mutex);
    assert_ticket_invariants(&s);
    ++g_scenarios;
    CHECK(submit_close(&s) == RES_OK);
    stream_stop(&s);
}

static void test_worker_counts_and_ticket_stress(uint32_t workers, uint32_t iterations)
{
    Stream s;
    uint32_t i;
    stream_init(&s, workers, 32U);
    for (i = 0; i < iterations; ++i) {
        (void)submit_refill(&s, i % PAGE_COUNT, 32U, 0);
    }
    wait_execution(&s, iterations);
    (void)pthread_mutex_lock(&s.mutex);
    CHECK(s.next_ticket == iterations);
    CHECK(s.execution_pointer == iterations);
    CHECK(s.retired_count == iterations);
    CHECK(s.state == ST_READY);
    (void)pthread_mutex_unlock(&s.mutex);
    assert_ticket_invariants(&s);
    ++g_scenarios;
    CHECK(submit_close(&s) == RES_OK);
    stream_stop(&s);
}

int main(void)
{
    test_refill_vs_seek_stale_eof();
    (void)printf("PASS: refill worker vs seek (two workers, stale EOF rejected)\n");
    test_uninit_vs_paused_seek();
    (void)printf("PASS: uninit vs accepted paused seek worker\n");
    test_uninit_with_accepted_job_queued();
    (void)printf("PASS: uninit drains a previously accepted queued job\n");
    test_worker_commit_then_seek_invalidates();
    (void)printf("PASS: worker publication before seek, then invalidation\n");
    test_reader_gate_blocks_seek_and_close();
    (void)printf("PASS: active reader excludes seek and uninit\n");
    test_zero_frame_eof_and_partial_page();
    (void)printf("PASS: partial-page and zero-frame EOF publication\n");
    test_ticket_sequence_wraps_under_two_workers();
    (void)printf("PASS: 32-bit ticket wrap with two workers\n");
    test_worker_counts_and_ticket_stress(1U, 500U);
    (void)printf("PASS: single-worker ticket stress (500 jobs)\n");
    test_worker_counts_and_ticket_stress(2U, 1000U);
    (void)printf("PASS: two-worker ticket stress (1000 jobs)\n");
    (void)printf("PASS: %lu checks across %lu real-thread scenarios\n", g_checks, g_scenarios);
    return EXIT_SUCCESS;
}
