/*
 * Runtime probe for the atomic backend selected by miniaudio.
 *
 * This reports lock-free capability for the actual aligned object addresses
 * used by this process. A false result is informational: miniaudio may use a
 * compiler/runtime helper or its legacy global spinlock fallback.
 *
 * This is not a real-time benchmark and does not prove bounded latency.
 */
#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#include "miniaudio.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static const char* get_atomic_backend_name(void)
{
#if defined(MA_ATOMIC_MODERN_GCC)
    return "modern-gcc-clang-__atomic-builtins";
#elif defined(MA_ATOMIC_MODERN_MSVC)
    return "modern-msvc-interlocked";
#elif defined(MA_ATOMIC_LEGACY_MSVC)
    return "legacy-msvc-interlocked";
#elif defined(MA_ATOMIC_LEGACY_MSVC_ASM)
    return "legacy-msvc-x86-asm";
#elif defined(MA_ATOMIC_LEGACY_GCC)
    return "legacy-gcc-sync-builtins";
#elif defined(MA_ATOMIC_LEGACY_GCC_ASM)
    return "legacy-gcc-x86-asm-fallback";
#elif defined(MA_ATOMIC_CHIBICC)
    return "chibicc-builtins";
#else
    return "unknown";
#endif
}

static const char* get_architecture_name(void)
{
#if defined(MA_X64)
    return "x86_64";
#elif defined(MA_X86)
    return "x86";
#elif defined(MA_ARM64)
    return "arm64";
#elif defined(MA_ARM32)
    return "arm32";
#elif defined(MA_RISCV64)
    return "riscv64";
#elif defined(MA_RISCV32)
    return "riscv32";
#elif defined(MA_ATOMIC_PPC64)
    return "ppc64";
#elif defined(MA_ATOMIC_PPC32)
    return "ppc32";
#else
    return "unknown";
#endif
}

static int test_atomic_32(volatile ma_uint32* value)
{
    ma_uint32 oldValue;

    oldValue = ma_atomic_compare_and_swap_32(value, 0U, 1U);
    if (oldValue != 0U) return 0;

    if (ma_atomic_load_32(value) != 1U) return 0;

    ma_atomic_store_32(value, 2U);
    if (ma_atomic_load_32(value) != 2U) return 0;

    oldValue = ma_atomic_exchange_32(value, 3U);
    if (oldValue != 2U) return 0;

    return ma_atomic_load_32(value) == 3U;
}

static int test_atomic_64(volatile ma_uint64* value)
{
    ma_uint64 oldValue;

    oldValue = ma_atomic_compare_and_swap_64(value, 0U, 1U);
    if (oldValue != 0U) return 0;

    if (ma_atomic_load_64(value) != 1U) return 0;

    ma_atomic_store_64(value, 2U);
    if (ma_atomic_load_64(value) != 2U) return 0;

    oldValue = ma_atomic_exchange_64(value, 3U);
    if (oldValue != 2U) return 0;

    return ma_atomic_load_64(value) == 3U;
}

int main(void)
{
    MA_ATOMIC(4, ma_uint32) value32 = 0U;
    MA_ATOMIC(8, ma_uint64) value64 = 0U;
    ma_bool32 isLockFree32;
    ma_bool32 isLockFree64;
    uintptr_t address32;
    uintptr_t address64;

    address32 = (uintptr_t)&value32;
    address64 = (uintptr_t)&value64;

    isLockFree32 = ma_atomic_is_lock_free_32(&value32);
    isLockFree64 = ma_atomic_is_lock_free_64(&value64);

    (void)printf("atomic_backend=%s\n", get_atomic_backend_name());
    (void)printf("architecture=%s\n", get_architecture_name());
#if defined(MA_64BIT)
    (void)printf("pointer_bits=64\n");
#elif defined(MA_32BIT)
    (void)printf("pointer_bits=32\n");
#else
    (void)printf("pointer_bits=unknown\n");
#endif
    (void)printf("atomic32_size=%u\n", (unsigned int)sizeof(value32));
    (void)printf("atomic32_alignment_remainder=%u\n", (unsigned int)(address32 % 4U));
    (void)printf("atomic32_is_lock_free=%u\n", (unsigned int)isLockFree32);
    (void)printf("atomic64_size=%u\n", (unsigned int)sizeof(value64));
    (void)printf("atomic64_alignment_remainder=%u\n", (unsigned int)(address64 % 8U));
    (void)printf("atomic64_is_lock_free=%u\n", (unsigned int)isLockFree64);
#if defined(MA_ATOMIC_IS_LOCK_FREE_32)
    (void)printf("atomic32_compile_time_lock_free_macro=1\n");
#else
    (void)printf("atomic32_compile_time_lock_free_macro=0_or_runtime\n");
#endif
#if defined(MA_ATOMIC_IS_LOCK_FREE_64)
    (void)printf("atomic64_compile_time_lock_free_macro=1\n");
#else
    (void)printf("atomic64_compile_time_lock_free_macro=0_or_runtime\n");
#endif

    if ((address32 % 4U) != 0U || (address64 % 8U) != 0U) {
        (void)fprintf(stderr, "FAIL: MA_ATOMIC object alignment is insufficient.\n");
        return EXIT_FAILURE;
    }

    if (!test_atomic_32(&value32)) {
        (void)fprintf(stderr, "FAIL: 32-bit atomic operation sequence.\n");
        return EXIT_FAILURE;
    }

    if (!test_atomic_64(&value64)) {
        (void)fprintf(stderr, "FAIL: 64-bit atomic operation sequence.\n");
        return EXIT_FAILURE;
    }

    (void)printf("atomic_operation_checks=PASS\n");
    (void)printf("NOTE: lock-free reporting is not a latency or hard-real-time guarantee.\n");
    return EXIT_SUCCESS;
}
