#!/usr/bin/env bash
# Run from MSYS2 UCRT64. Produces an unattended 120-second WASAPI diagnostic and TXT logs.
set -Eeuo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
STAMP="$(date +%Y%m%d-%H%M%S)"
OUT_DIR="$ROOT/test-results/windows-wasapi-$STAMP"
BUILD_DIR="$ROOT/build/windows-wasapi-diagnostic"
mkdir -p "$OUT_DIR" "$BUILD_DIR"

fail() {
    printf 'ERROR: %s\n' "$*" >&2
    exit 1
}

command -v cmake >/dev/null 2>&1 || fail "cmake not found. Install it in MSYS2 UCRT64."
command -v ninja >/dev/null 2>&1 || fail "ninja not found. Install it in MSYS2 UCRT64."
command -v g++ >/dev/null 2>&1 || fail "g++ not found. Open the MSYS2 UCRT64 shell."

TARGET="$(g++ -dumpmachine 2>/dev/null || true)"
case "$TARGET" in
    *mingw*|*w64*) ;;
    *) fail "g++ target is '$TARGET', not a native MinGW Windows target. Use the MSYS2 UCRT64 shell." ;;
esac

ENV_LOG="$OUT_DIR/00_environment.txt"
DEV_BEFORE="$OUT_DIR/01_audio_devices_before.txt"
CTEST_LOG="$OUT_DIR/02_offline_tests.txt"
RUNTIME_LOG="$OUT_DIR/03_wasapi_auto_runtime.txt"
CONSOLE_LOG="$OUT_DIR/04_console_transcript.txt"
DEV_AFTER="$OUT_DIR/05_audio_devices_after.txt"
SUMMARY="$OUT_DIR/06_summary.txt"
UPLOAD_BUNDLE="$OUT_DIR/07_upload_this.txt"

{
    echo "WASAPI_DIAGNOSTIC_RUN=$STAMP"
    echo "PROJECT_ROOT=$ROOT"
    echo "OUTPUT_DIR=$OUT_DIR"
    echo "MSYSTEM=${MSYSTEM:-unknown}"
    echo "MSYSTEM_PREFIX=${MSYSTEM_PREFIX:-unknown}"
    echo "MINGW_CHOST=${MINGW_CHOST:-unknown}"
    echo "GXX_TARGET=$TARGET"
    echo
    echo "--- uname ---"
    uname -a || true
    echo
    echo "--- g++ ---"
    g++ --version || true
    echo
    echo "--- gcc ---"
    gcc --version || true
    echo
    echo "--- cmake ---"
    cmake --version || true
    echo
    echo "--- ninja ---"
    ninja --version || true
} > "$ENV_LOG" 2>&1

capture_windows_audio_devices() {
    local output_file="$1"
    if command -v powershell.exe >/dev/null 2>&1; then
        powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass -Command '
            $ErrorActionPreference = "Continue"
            "CapturedAt=" + (Get-Date -Format o)
            "--- Windows ---"
            Get-CimInstance Win32_OperatingSystem | Select-Object Caption,Version,BuildNumber,OSArchitecture | Format-List
            "--- Sound devices (Win32_SoundDevice) ---"
            Get-CimInstance Win32_SoundDevice | Select-Object Name,Manufacturer,Status,PNPDeviceID,ConfigManagerErrorCode | Format-List
            "--- Audio endpoints (Get-PnpDevice) ---"
            if (Get-Command Get-PnpDevice -ErrorAction SilentlyContinue) {
                Get-PnpDevice -Class AudioEndpoint -ErrorAction SilentlyContinue | Select-Object Status,FriendlyName,InstanceId,Class,Problem | Format-List
                "--- Audio device PnP nodes ---"
                Get-PnpDevice -Class Media -ErrorAction SilentlyContinue | Select-Object Status,FriendlyName,InstanceId,Problem | Format-List
            } else { "Get-PnpDevice cmdlet unavailable; Win32_SoundDevice list is provided above." }
            "--- Windows audio services ---"
            Get-Service Audiosrv,AudioEndpointBuilder -ErrorAction SilentlyContinue | Select-Object Name,Status,StartType | Format-List
        ' > "$output_file" 2>&1 || true
    else
        {
            echo "PowerShell was not found from this MSYS2 shell."
            echo "Capture the Windows Sound output device list manually if possible."
        } > "$output_file"
    fi
}

capture_windows_audio_devices "$DEV_BEFORE"

printf '\n=== Configure Windows WASAPI diagnostic build ===\n'
cmake -S "$ROOT" -B "$BUILD_DIR" -G Ninja \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_C_COMPILER="${CC:-gcc}" \
    -DCMAKE_CXX_COMPILER="${CXX:-g++}" \
    2>&1 | tee "$OUT_DIR/01_cmake_configure.txt"

printf '\n=== Build native WASAPI test and offline test targets ===\n'
cmake --build "$BUILD_DIR" --target wasapi_auto_diagnostic_test wasapi_diagnostic_test wasapi_smoke_test audio_tests miniaudio_fader_tests --parallel \
    2>&1 | tee "$OUT_DIR/01_build.txt"

printf '\n=== Run deterministic offline tests ===\n'
set +e
ctest --test-dir "$BUILD_DIR" --output-on-failure 2>&1 | tee "$CTEST_LOG"
CTEST_STATUS=${PIPESTATUS[0]}
set -e

printf '\n=== Run fully automatic live WASAPI diagnostic (120 seconds) ===\n'
set +e
"$BUILD_DIR/wasapi_auto_diagnostic_test.exe" "$RUNTIME_LOG" 120 2>&1 | tee "$CONSOLE_LOG"
WASAPI_STATUS=${PIPESTATUS[0]}
set -e

capture_windows_audio_devices "$DEV_AFTER"

{
    echo "WASAPI_DIAGNOSTIC_RUN=$STAMP"
    echo "CTEST_EXIT_CODE=$CTEST_STATUS"
    echo "WASAPI_DIAGNOSTIC_EXIT_CODE=$WASAPI_STATUS"
    echo "GXX_TARGET=$TARGET"
    echo "RUNTIME_LOG=$RUNTIME_LOG"
    echo "DEVICE_SNAPSHOT_BEFORE=$DEV_BEFORE"
    echo "DEVICE_SNAPSHOT_AFTER=$DEV_AFTER"
    if [[ -f "$RUNTIME_LOG" ]]; then
        echo "--- Runtime key results ---"
        grep -E 'ENGINE_INITIALIZE|AUTOMATIC_RESULT|OS_ENDPOINT_TRANSITION|OS_NOTIFICATION_COUNTS|DEFAULT_CONSOLE_ID_CHANGED|FINAL_DEVICE_RECOVERIES|FINAL_BACKEND_|TEST_COMPLETE|FATAL|FAIL' "$RUNTIME_LOG" || true
    fi
    if [[ "$CTEST_STATUS" -eq 0 && "$WASAPI_STATUS" -eq 0 ]]; then
        echo "OVERALL_RESULT=BASIC_TESTS_PASS"
        if [[ -f "$RUNTIME_LOG" ]]; then
            grep -E '^(AUTOMATIC_RESULT|OS_ENDPOINT_NOTIFICATION_OBSERVED|WINDOWS_ENDPOINT_SIGNAL_OBSERVED|FINAL_DEVICE_RECOVERIES|ONE_SHOT_PROBE_WAS_QUEUED|MAX_ENDPOINT_PEAK_OBSERVED)=' "$RUNTIME_LOG" || true
            echo "--- Jack capability baseline ---"
            grep '| T0_BASELINE |' "$RUNTIME_LOG" || true
        fi
    else
        echo "OVERALL_RESULT=CHECK_LOGS"
    fi
} > "$SUMMARY"

# One combined UTF-8 text file makes it easy to send the complete evidence back.
{
    for file in "$ENV_LOG" "$DEV_BEFORE" "$OUT_DIR/01_cmake_configure.txt" \
                "$OUT_DIR/01_build.txt" "$CTEST_LOG" "$RUNTIME_LOG" \
                "$CONSOLE_LOG" "$DEV_AFTER" "$SUMMARY"; do
        if [[ -f "$file" ]]; then
            printf '\n\n==================== %s ====================\n' "$(basename "$file")"
            cat "$file"
        fi
    done
} > "$UPLOAD_BUNDLE"

printf '\n=== Diagnostic files ===\n'
printf 'Output folder: %s\n' "$OUT_DIR"
find "$OUT_DIR" -maxdepth 1 -type f -name '*.txt' -printf '%f\n' | sort
printf '\nSummary: %s\n' "$SUMMARY"

if [[ "$CTEST_STATUS" -ne 0 || "$WASAPI_STATUS" -ne 0 ]]; then
    exit 20
fi
