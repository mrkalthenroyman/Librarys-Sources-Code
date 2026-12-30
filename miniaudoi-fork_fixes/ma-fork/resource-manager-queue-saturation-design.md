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
