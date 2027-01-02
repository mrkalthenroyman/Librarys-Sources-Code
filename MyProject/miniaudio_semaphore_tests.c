/* Native and portable POSIX/Win32 semaphore contract tests. */
#define MA_NO_DEVICE_IO
#define MA_NO_ENGINE
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <limits.h>
#include <stdio.h>

static int gFailures;
#define CHECK(x) do { if (!(x)) { \
    printf("FAIL: %s (line %d)\n", #x, __LINE__); ++gFailures; \
} } while (0)

static void testNegativeInitialValueRejected(void)
{
    ma_semaphore semaphore;
#if defined(MA_POSIX)
    semaphore.value = 77;
#else
    semaphore = NULL;
#endif
    const ma_result result = ma_semaphore_init(-1, &semaphore);
    CHECK(result == MA_INVALID_ARGS);
#if defined(MA_POSIX)
    CHECK(semaphore.value == 77);
#endif
    CHECK(ma_semaphore_init(0, NULL) == MA_INVALID_ARGS);
    /* A failed initialization must not be followed by uninit/wait/release. */
}

static void testZeroInitialValue(void)
{
    ma_semaphore semaphore;
    ma_result result = ma_semaphore_init(0, &semaphore);
    CHECK(result == MA_SUCCESS);
    if (result != MA_SUCCESS) return;

    const ma_result releaseFirst = ma_semaphore_release(&semaphore);
    const ma_result releaseSecond = ma_semaphore_release(&semaphore);
    CHECK(releaseFirst == MA_SUCCESS);
    CHECK(releaseSecond == MA_SUCCESS);
    /* Never enter a potentially blocking wait unless both matching posts succeeded. */
    if (releaseFirst == MA_SUCCESS && releaseSecond == MA_SUCCESS) {
        CHECK(ma_semaphore_wait(&semaphore) == MA_SUCCESS);
        CHECK(ma_semaphore_wait(&semaphore) == MA_SUCCESS);
    }
    ma_semaphore_uninit(&semaphore);
}

static void testPositiveInitialValue(void)
{
    ma_semaphore semaphore;
    ma_result result = ma_semaphore_init(1, &semaphore);
    CHECK(result == MA_SUCCESS);
    if (result != MA_SUCCESS) return;

    CHECK(ma_semaphore_wait(&semaphore) == MA_SUCCESS);
    ma_semaphore_uninit(&semaphore);
}

int main(void)
{
    testNegativeInitialValueRejected();
    testZeroInitialValue();
    testPositiveInitialValue();
    printf("miniaudio semaphore C checks: %s (%d failures)\n",
           gFailures ? "FAIL" : "PASS", gFailures);
    return gFailures ? 1 : 0;
}
