# Resource Manager queue-saturation review and patch 0023 design

Status: source review / design only. No implementation change is included in this note.

Reviewed against the pinned upstream miniaudio 0.11.26 header (SHA-256 recorded in `upstream/SHA256SUMS`) and the current review patch stack 0001–0022. Patch 0001's modified node-ordering code was inspected from its patch file.

## Confirmed queue behavior

- `ma_job_queue_post()` first allocates a slot from the queue's slot allocator. If no slot is available, it returns the allocator error (normally `MA_OUT_OF_MEMORY`) before publishing the job.
- Queue initialization allocates one slot as the dummy linked-list head. Therefore a configured capacity of 2 provides one queued-job slot in the current implementation. Tests should use this implementation fact rather than assuming configured capacity equals usable jobs.
- In blocking mode, `ma_job_queue_next()` waits on the queue semaphore. A cleanup fallback must not call this blocking path merely to check whether work is available; doing so can deadlock when the queue becomes empty while another worker owns the predecessor job.
- POSIX `ma_semaphore` is implemented with a mutex, condition variable and integer count; Windows uses a kernel semaphore handle. A private try-wait operation is technically implementable on both paths (POSIX: inspect/decrement under its semaphore mutex; Windows: zero-timeout wait). It should remain internal unless a public API need is established.

## Cleanup-post failure paths

### 1. Last-reference node release

Patch 0001 marks the node `MA_UNAVAILABLE` and reserves the free-node execution order under the BST lock, preventing a racing page job from being posted after the free order. It then posts `FREE_DATA_BUFFER_NODE`.

If the queue is full, the post fails after the node has already been detached from the BST and after the order has been reserved. The current function returns the error without freeing the node or retiring that order. This is a confirmed source-level orphan/order-hole path.

### 2. Data-buffer uninitialization

When the buffer is not yet `MA_SUCCESS`, `ma_resource_manager_data_buffer_uninit()` sets its result to `MA_UNAVAILABLE`, reserves a `FREE_DATA_BUFFER` order and posts the job. If posting fails, it destroys the inline notification and returns; the object remains unavailable and the reserved order remains outstanding. A retry is not a safe recovery because it reserves a later order behind the missing one.

### 3. Data-stream uninitialization

`ma_resource_manager_data_stream_uninit()` sets the stream unavailable, initializes an inline notification without checking the result, reserves the free order, calls `ma_resource_manager_post_job()` without checking its result, and then waits for the notification unconditionally. If the queue is full, the free job is not queued and the wait can remain unsignalled indefinitely. This path also needs to check notification initialization failure before mutating stream state.

## Related queue-admission failures (recorded for a separate follow-up)

These are not all teardown jobs, so they should not be blended into the first implementation without dedicated state-transition tests:

- `ma_resource_manager_data_stream_init_ex()` reserves its initial load order before posting. On post failure it releases notifications/fences and frees the copied path, but leaves the public stream base initialized with a busy result and an outstanding order.
- `ma_resource_manager_data_stream_seek_to_pcm_frame()` increments `seekCounter`, changes the absolute cursor and invalidates both pages before posting. A failed post leaves those state changes in place.
- `ma_resource_manager_data_stream_unmap()` advances the cursor, invalidates the consumed page and switches page state before posting the refill job. A failed post leaves the stream without that refill job.
- Several job handlers re-post an already-dequeued job when its order is not current. If that re-post fails, the job is lost and its order remains outstanding. The inventory includes Resource Manager node, buffer and stream handlers. Patch 0001's dedicated node-page posting helper rolls back its *new* page-order reservation on failure; it does not cover the generic out-of-order re-post branches.
- The asynchronous data-buffer initial load path already returns a posting error and patch 0022 cleans the failed public object, but the subsequent node unacquire still needs its own safe queue-full behavior.

## Patch 0023: proposed bounded scope

Target the three terminal cleanup jobs only: `FREE_DATA_BUFFER_NODE`, `FREE_DATA_BUFFER`, and `FREE_DATA_STREAM`.

The preferred recovery direction is an execution-order-preserving helping fallback, not an unconditional counter decrement:

1. Construct the free job and reserve its execution order exactly once, after making the target unavailable as the existing lifecycle requires.
2. Try to enqueue it normally.
3. If enqueue fails because the queue is full, keep the original job and its order on the current stack. Do not decrement the execution counter and do not return while leaving the object unavailable.
4. Use an internal nonblocking queue pop (including a private semaphore try-wait for blocking queue mode) to help retire earlier queued jobs. If the predecessor is already executing on another worker, yield and observe the target execution pointer rather than blocking on the queue semaphore.
5. Once the target execution pointer reaches the free job's order, invoke the same free-job processor inline. This retires the reserved order through the existing free handler and preserves the ordering boundary.
6. For data-stream uninit, check inline-notification initialization. Wait on the notification only after the free job was queued or the inline fallback has completed; never wait after a failed post with no fallback.

This is a design hypothesis, not yet a proven implementation. The main remaining concurrency question is how the helping loop handles unrelated jobs it dequeues: those jobs may themselves encounter an out-of-order re-post while other producers are filling the queue. The helper must not drop such a job. Before patch 0023 is committed, either prove that the helper can safely retain/requeue such jobs under contention, or constrain the helping mechanism so it cannot consume an unrelated job whose processing might need to re-post.

A plain spin on the target pointer is insufficient when the only worker is the current worker and the predecessor is still queued. A blocking `ma_resource_manager_next_job()` call is also insufficient because another worker can consume the last queued job between the failure and the wait.

## Regression plan

Use `MA_RESOURCE_MANAGER_FLAG_NON_BLOCKING`, zero worker threads and bounded manual pumping first; then run threaded stress separately.

1. **Node cleanup after connector-init queue-full failure:** with queue capacity 2 (one usable job slot), enqueue the node load job, force the data-buffer load post to fail, and exercise patch 0022's cleanup. Verify the node is removed/freed, no execution-order hole remains, the public buffer is zeroed, and allocator allocations balance frees.
2. **Data-buffer free fallback:** fill all usable queue slots before calling uninit on a busy buffer. Verify uninit completes, its connector/source are released once, and execution counters converge.
3. **Data-stream free fallback:** fill the queue before stream uninit. Verify it returns rather than waiting forever, closes/frees stream resources once, and leaves no pending order.
4. **Notification-init failure:** inject failure if the inline-notification abstraction can be fault-injected; verify stream state is unchanged and no wait is attempted.
5. **Threaded stress:** repeat free-vs-load/page races with 1, 2 and several workers under TSan/ASan. Queue capacity must be deliberately small. Record whether the helper ever consumes a job whose own re-post then fails.

## Explicit non-goals for patch 0023

Do not silently claim that all Resource Manager queue-saturation paths are fixed. Stream init/seek/unmap admission failures and generic out-of-order re-post failures need a separate patch/test batch unless their repair is required by the final 0023 implementation. Do not add a blind `fetch_sub` to execution counters: that can create order reuse or free a node while an older job still references it.


## Deterministic queue-full node-free reproducer — baseline confirmed

Added `test_queue_full_reproduces_missing_node_free_job()` to
`tests/resource_manager_decoder_lifecycle.c`. This is a pre-fix reproducer,
not a claim that the queue-saturation defect has been repaired.

Test setup and sequence:
- Resource Manager flag: `MA_RESOURCE_MANAGER_FLAG_NON_BLOCKING`.
- Worker count: 0; the test manually pumps the real Resource Manager queue.
- Queue capacity: 2. One slot is occupied by the queue's dummy head at
  initialization, leaving exactly one usable queued-job slot.
- Data source flags: `DECODE | ASYNC | UNKNOWN_LENGTH`.
- Node acquisition posts `LOAD_DATA_BUFFER_NODE` into the only usable slot.
- Posting `LOAD_DATA_BUFFER` then fails with `MA_OUT_OF_MEMORY`.
- Patch 0022's failure cleanup calls node unacquire. The node is detached from
  the BST and marked unavailable, but posting `FREE_DATA_BUFFER_NODE` also
  fails because the earlier load-node job still occupies the queue.
- Pumping the queued load-node job returns `MA_UNAVAILABLE`; the next queue
  read returns `MA_NO_DATA_AVAILABLE`. No free-node job is waiting behind it.
- After Resource Manager teardown, the test allocator reports 4 successful
  allocations and 3 frees: exactly one allocation remains orphaned.

The first version of the regression had an invalid accounting baseline: it
started measuring after Resource Manager initialization, then counted the
queue's teardown free without counting the queue's earlier allocation. The
test was corrected to use the allocator counters from zero, so initialization
and teardown are measured symmetrically. No library code was changed.

GitHub Actions run [52851851113](https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52851851113) passed:
- `QUEUE_NODE_FREE_SATURATION=REPRODUCED loadJob=-22 empty=-32 alloc=4 free=3 leakedAllocations=1`
- `RESOURCE_MANAGER_DECODER_LIFECYCLE=PASS`
- Paged buffer cursor and decoded-page progress tests passed.
- Ordered patch replay 0001–0022 passed.
- GCC warning build passed.

The test currently expects the defect to be reproduced so the CI remains green
while preserving proof of the baseline. After a verified fix is implemented,
change the expected condition to require the cleanup to be resolved and
counters to balance. Keep this test in the lifecycle target.


## Patch 0023 — deferred node cleanup after queue saturation

Patch 0023 implements the narrow first repair: the last-reference
`FREE_DATA_BUFFER_NODE` path when the Resource Manager job queue rejects the
free job with `MA_OUT_OF_MEMORY`.

The implementation deliberately does not dequeue or execute unrelated queue
items, does not grow the queue, and does not change public structure layouts or
the public API. It preserves the existing per-node execution order:

1. Under the BST lock, reserve the final free order first, then mark the node
   `MA_UNAVAILABLE`. This closes admission to later page jobs before the
   unqueued free order is considered for rollback.
2. If posting `FREE_DATA_BUFFER_NODE` fails with `MA_OUT_OF_MEMORY`, reacquire
   the BST lock and compare-exchange the execution counter from
   `job.order + 1` back to `job.order`. The node has already been made
   unavailable under the same lock, so no later node job can reserve another
   order.
3. The load-node and page-node handlers retire their execution pointer through
   a shared completion helper. The helper serializes completion with rollback
   under the BST lock and frees the detached zero-reference node once the
   execution pointer catches the counter.
4. The final free is claimed with an atomic transition from
   `MA_UNAVAILABLE` to `MA_CANCELLED`, preventing a second helper from
   claiming the same node. The synchronous already-loaded path also serializes
   its final execution-counter check and free with the BST lock.
5. The `WAIT_INIT` load-node path already owns the BST lock while executing
   inline, so the completion helper accepts an explicit lock-held flag and
   does not recursively acquire the mutex.

The regression was changed from a baseline reproducer into a required
resolution test. It still proves the queue is empty after the earlier load
job retires, but now requires symmetric allocation/free accounting:
`QUEUE_NODE_FREE_SATURATION=RESOLVED loadJob=-22 empty=-32 alloc=4 free=4`.
The full lifecycle test reports `RESOURCE_MANAGER_DECODER_LIFECYCLE=PASS`.

GitHub Actions run
[52859173641](https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52859173641)
completed successfully. It verified the immutable upstream checksum, replayed
patches 0001–0023 in order, passed the paged-buffer cursor and decoded-page
progress tests, passed the lifecycle test with the resolved marker above, and
passed the GCC warning build (GNU89, C11, and C++17 checks).

Scope boundary: Patch 0023 fixes only queue-saturation cleanup of
`FREE_DATA_BUFFER_NODE`. The separately identified
`FREE_DATA_BUFFER` and `FREE_DATA_STREAM` post-failure paths, as well as
out-of-order handlers whose re-post can fail, remain open for separate
analysis and regression coverage. The deterministic regression validates the
one-slot manual-pump scenario; broader multi-worker stress coverage remains a
separate validation item.
