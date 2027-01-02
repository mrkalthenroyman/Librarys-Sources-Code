#!/usr/bin/env python3
"""
Safely apply the RP-01 typed POSIX semaphore change to MyProject/miniaudio.h.

The script is intentionally tied to one reviewed Git blob. It refuses to patch
any other version, verifies every exact anchor before writing, and supports
--dry-run. It does not build or run tests.
"""
import argparse
import hashlib
import os
from pathlib import Path
import sys

EXPECTED_GIT_BLOB = "28fb95cfcbb529a30fa4a5c77b3f9dfbe031ef47"


def git_blob_sha(data):
    return hashlib.sha1(b"blob " + str(len(data)).encode("ascii") + b"\0" + data).hexdigest()


def replace_once(source, old, new, label):
    count = source.count(old)
    if count != 1:
        raise RuntimeError(
            "{}: expected one exact source anchor, found {}; no file was changed.".format(label, count)
        )
    return source.replace(old, new, 1)


def transform(source):
    source = replace_once(
        source,
        '''#ifndef miniaudio_h
#define miniaudio_h

#ifdef __cplusplus
extern "C" {
#endif''',
        '''#ifndef miniaudio_h
#define miniaudio_h

/*
Native POSIX semaphore selection is done before the public ma_semaphore type.
Keep the C++ placement-new header outside the following extern "C" block.
*/
#if defined(__linux__) && !defined(_WIN32) && !defined(MA_WIN32) && !defined(MA_NO_THREADING) && !defined(MA_NO_NATIVE_SEMAPHORE)
    #include <semaphore.h>
    #include <errno.h>
    #define MA_USE_NATIVE_SEMAPHORE
    #if defined(__cplusplus)
        #include <new>
    #endif
#endif

#ifdef __cplusplus
extern "C" {
#endif''',
        "early native semaphore detection",
    )

    source = replace_once(
        source,
        '''    #if defined(MA_POSIX)
        typedef struct
        {
            int value;
            ma_pthread_mutex_t lock;
            ma_pthread_cond_t cond;
        } ma_semaphore;
    #elif defined(MA_WIN32)''',
        '''    #if defined(MA_POSIX)
        #if defined(MA_USE_NATIVE_SEMAPHORE)
            typedef union
            {
                ma_pthread_mutex_t mutex;
                sem_t native;
            } ma_semaphore_lock;
            typedef struct
            {
                int value;
                ma_semaphore_lock lock;
                ma_pthread_cond_t cond; /* Retained for legacy public layout compatibility. */
            } ma_semaphore;

            typedef struct { char c; sem_t value; } ma_semaphore_sem_alignment;
            typedef struct { char c; ma_pthread_mutex_t value; } ma_semaphore_mutex_alignment;
            typedef struct { char c; ma_semaphore_lock value; } ma_semaphore_union_alignment;
            typedef struct
            {
                int value;
                ma_pthread_mutex_t lock;
                ma_pthread_cond_t cond;
            } ma_semaphore_legacy_layout;
            typedef struct { char c; ma_semaphore value; } ma_semaphore_public_alignment;
            typedef struct { char c; ma_semaphore_legacy_layout value; } ma_semaphore_legacy_public_alignment;

            typedef char ma_semaphore_native_size_check[
                (sizeof(sem_t) <= sizeof(ma_pthread_mutex_t) &&
                 sizeof(ma_semaphore_lock) == sizeof(ma_pthread_mutex_t)) ? 1 : -1];
            typedef char ma_semaphore_native_alignment_check[
                (offsetof(ma_semaphore_sem_alignment, value) ==
                 offsetof(ma_semaphore_mutex_alignment, value) &&
                 offsetof(ma_semaphore_union_alignment, value) ==
                 offsetof(ma_semaphore_mutex_alignment, value)) ? 1 : -1];
            typedef char ma_semaphore_public_layout_check[
                (sizeof(ma_semaphore) == sizeof(ma_semaphore_legacy_layout) &&
                 offsetof(ma_semaphore, value) == offsetof(ma_semaphore_legacy_layout, value) &&
                 offsetof(ma_semaphore, lock) == offsetof(ma_semaphore_legacy_layout, lock) &&
                 offsetof(ma_semaphore, cond) == offsetof(ma_semaphore_legacy_layout, cond) &&
                 offsetof(ma_semaphore_public_alignment, value) ==
                 offsetof(ma_semaphore_legacy_public_alignment, value)) ? 1 : -1];
        #else
            typedef struct
            {
                int value;
                ma_pthread_mutex_t lock;
                ma_pthread_cond_t cond;
            } ma_semaphore;
        #endif
    #elif defined(MA_WIN32)''',
        "typed semaphore public storage",
    )

    source = replace_once(
        source,
        '''        #if defined(MA_LINUX) && !defined(MA_NO_NATIVE_SEMAPHORE)
            #include <semaphore.h>   /* sem_t. sem_post() is lock-free (futex based), unlike a mutex+condvar semaphore. */
            #include <errno.h>
            #define MA_USE_NATIVE_SEMAPHORE
        #endif''',
        "",
        "remove implementation-time semaphore detection",
    )

    source = replace_once(
        source,
        '''    if (pSemaphore == NULL) {
        return MA_INVALID_ARGS;
    }

    pSemaphore->value = initialValue;   /* Unused by the native implementation. */

    if (sem_init((sem_t*)&pSemaphore->lock, 0, (unsigned int)initialValue) != 0) {''',
        '''    if (pSemaphore == NULL || initialValue < 0) {
        return MA_INVALID_ARGS;
    }

    pSemaphore->value = initialValue;   /* Unused by the native implementation. */
#ifdef __cplusplus
    /* Start the native union member's lifetime before initializing the semaphore. */
    ::new ((void*)&pSemaphore->lock.native) sem_t;
#endif

    if (sem_init(&pSemaphore->lock.native, 0, (unsigned int)initialValue) != 0) {''',
        "native semaphore init",
    )
    source = replace_once(
        source, "sem_destroy((sem_t*)&pSemaphore->lock);",
        "sem_destroy(&pSemaphore->lock.native);", "native semaphore destroy"
    )
    source = replace_once(
        source, "while (sem_wait((sem_t*)&pSemaphore->lock) != 0) {",
        "while (sem_wait(&pSemaphore->lock.native) != 0) {", "native semaphore wait"
    )
    source = replace_once(
        source, "if (sem_post((sem_t*)&pSemaphore->lock) != 0) {",
        "if (sem_post(&pSemaphore->lock.native) != 0) {", "native semaphore release"
    )

    source = replace_once(
        source,
        '''    if (pSemaphore == NULL) {
        return MA_INVALID_ARGS;
    }

    pSemaphore->value = initialValue;

    result = pthread_mutex_init((pthread_mutex_t*)&pSemaphore->lock, NULL);''',
        '''    if (pSemaphore == NULL || initialValue < 0) {
        return MA_INVALID_ARGS;
    }

    pSemaphore->value = initialValue;

    result = pthread_mutex_init((pthread_mutex_t*)&pSemaphore->lock, NULL);''',
        "portable POSIX initial value validation",
    )

    source = replace_once(
        source,
        '''static ma_result ma_semaphore_init__win32(int initialValue, ma_semaphore* pSemaphore)
{
    *pSemaphore = CreateSemaphore(NULL, (LONG)initialValue, LONG_MAX, NULL);''',
        '''static ma_result ma_semaphore_init__win32(int initialValue, ma_semaphore* pSemaphore)
{
    if (pSemaphore == NULL || initialValue < 0) {
        return MA_INVALID_ARGS;
    }

    *pSemaphore = CreateSemaphore(NULL, (LONG)initialValue, LONG_MAX, NULL);''',
        "Win32 initial value validation",
    )

    source = replace_once(
        source,
        '''    if (pSemaphore == NULL) {
        MA_ASSERT(MA_FALSE);    /* Fire an assert so the caller is aware of this bug. */
        return MA_INVALID_ARGS;
    }

#if defined(MA_POSIX)
    return ma_semaphore_init__posix(initialValue, pSemaphore);''',
        '''    if (pSemaphore == NULL) {
        MA_ASSERT(MA_FALSE);    /* Fire an assert so the caller is aware of this bug. */
        return MA_INVALID_ARGS;
    }
    if (initialValue < 0) {
        return MA_INVALID_ARGS;
    }

#if defined(MA_POSIX)
    return ma_semaphore_init__posix(initialValue, pSemaphore);''',
        "public initial value validation",
    )

    if source.count("initialValue < 0") != 4:
        raise RuntimeError("Expected four negative-initial-value guards.")
    if source.index("#include <new>") > source.index('extern "C" {'):
        raise RuntimeError("The placement-new header must remain outside extern C.")
    if source.index("#define MA_USE_NATIVE_SEMAPHORE") > source.index("} ma_semaphore;"):
        raise RuntimeError("Native semaphore detection must precede ma_semaphore.")
    if "ma_semaphore_public_layout_check" not in source:
        raise RuntimeError("Public semaphore layout assertions are missing.")
    if "::new ((void*)&pSemaphore->lock.native) sem_t;" not in source:
        raise RuntimeError("C++ union-member lifetime start is missing.")
    for call in ("init", "destroy", "wait", "post"):
        if "sem_{}((sem_t*)&pSemaphore->lock".format(call) in source:
            raise RuntimeError("Unsafe sem_t storage cast remains: sem_{}".format(call))
    return source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--header", type=Path, help="Override the default MyProject/miniaudio.h path.")
    parser.add_argument("--dry-run", action="store_true", help="Validate only; do not write.")
    args = parser.parse_args()

    script_path = Path(__file__).resolve()
    target = args.header.resolve() if args.header else script_path.parents[1] / "miniaudio.h"
    try:
        original = target.read_bytes()
    except OSError as exc:
        print("ERROR: cannot read {}: {}".format(target, exc), file=sys.stderr)
        return 2

    actual_sha = git_blob_sha(original)
    if actual_sha != EXPECTED_GIT_BLOB:
        print(
            "ERROR: unexpected miniaudio.h blob {}; expected {}. No file was changed.".format(
                actual_sha, EXPECTED_GIT_BLOB
            ),
            file=sys.stderr,
        )
        return 2

    try:
        updated = transform(original.decode("utf-8")).encode("utf-8")
    except (UnicodeDecodeError, RuntimeError) as exc:
        print("ERROR: {}".format(exc), file=sys.stderr)
        return 2

    new_sha = git_blob_sha(updated)
    if args.dry_run:
        print("DRY-RUN PASS: all exact anchors, layout declarations and invariants matched.")
        print("Original Git blob: {}".format(actual_sha))
        print("Result Git blob:   {}".format(new_sha))
        print("No file was changed.")
        return 0

    temporary = target.with_name(target.name + ".rp01.tmp")
    try:
        with temporary.open("wb") as stream:
            stream.write(updated)
        os.replace(str(temporary), str(target))
    except OSError as exc:
        try:
            temporary.unlink()
        except OSError:
            pass
        print("ERROR: atomic file replacement failed: {}".format(exc), file=sys.stderr)
        return 2

    print("APPLIED: typed POSIX semaphore storage and negative initial-value validation.")
    print("Original Git blob: {}".format(actual_sha))
    print("Result Git blob:   {}".format(new_sha))
    print("No build or test was run.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
