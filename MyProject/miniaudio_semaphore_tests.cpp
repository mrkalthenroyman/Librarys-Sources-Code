/* C++ union-member lifetime and semaphore API contract tests. */
#define MA_NO_DEVICE_IO
#define MA_NO_ENGINE
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <cstdio>
#include <limits>

static int gFailures;
#define CHECK(x) do { if (!(x)) { \
    std::printf("FAIL: %s (line %d)\n", #x, __LINE__); ++gFailures; \
} } while (0)

static void testNegativeInitialValueRejected()
{
    ma_semaphore semaphore{};
#if defined(MA_POSIX)
    semaphore.value = 77;
#else
    semaphore = nullptr;
#endif
    const ma_result result = ma_semaphore_init(-1, &semaphore);
    CHECK(result == MA_INVALID_ARGS);
#if defined(MA_POSIX)
    CHECK(semaphore.value == 77);
#endif
    CHECK(ma_semaphore_init(0, nullptr) == MA_INVALID_ARGS);
}

static void testNativeUnionMemberLifecycle()
{
    ma_semaphore semaphore{};
    ma_result result = ma_semaphore_init(0, &semaphore);
    CHECK(result == MA_SUCCESS);
    if (result != MA_SUCCESS) return;

    const ma_result releaseResult = ma_semaphore_release(&semaphore);
    CHECK(releaseResult == MA_SUCCESS);
    /* A failed post must not turn this regression test into an unbounded wait. */
    if (releaseResult == MA_SUCCESS) {
        CHECK(ma_semaphore_wait(&semaphore) == MA_SUCCESS);
    }
    ma_semaphore_uninit(&semaphore);
}

int main()
{
    testNegativeInitialValueRejected();
    testNativeUnionMemberLifecycle();
    std::printf("miniaudio semaphore C++ checks: %s (%d failures)\n",
                gFailures ? "FAIL" : "PASS", gFailures);
    return gFailures ? 1 : 0;
}
