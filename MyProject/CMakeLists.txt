cmake_minimum_required(VERSION 3.20)
project(MyProjectAudio LANGUAGES C CXX)

include(CTest)
find_package(Threads REQUIRED)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(AUDIO_ENGINE_SOURCES
    audio_engine.cpp
    audio_dsp.cpp
    audio_legacy.cpp
    audio_wasapi.cpp
)

# Production library: native WASAPI backend is enabled on Windows.
add_library(audio_engine STATIC ${AUDIO_ENGINE_SOURCES})
target_include_directories(audio_engine PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(audio_engine PUBLIC Threads::Threads)
if(WIN32)
    target_link_libraries(audio_engine PRIVATE ole32 uuid)
else()
    # The custom backend is Windows-only. Non-Windows builds use explicit offline rendering.
    target_compile_definitions(audio_engine PUBLIC AUDIO_EXTERNAL_BACKEND)
endif()

# Deterministic offline library used by tests on every platform, including Windows CI.
add_library(audio_engine_headless STATIC ${AUDIO_ENGINE_SOURCES})
target_include_directories(audio_engine_headless PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(audio_engine_headless PUBLIC AUDIO_EXTERNAL_BACKEND)
target_link_libraries(audio_engine_headless PUBLIC Threads::Threads)

if(MSVC)
    foreach(target audio_engine audio_engine_headless)
        target_compile_options(${target} PRIVATE /W4 /permissive- /EHsc)
    endforeach()
else()
    foreach(target audio_engine audio_engine_headless)
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endforeach()
endif()

if(WIN32)
    # Short manual smoke test and detailed interactive diagnostic test.
    add_executable(wasapi_smoke_test wasapi_smoke_test.cpp)
    target_link_libraries(wasapi_smoke_test PRIVATE audio_engine)

    add_executable(wasapi_diagnostic_test wasapi_diagnostic_test.cpp)
    target_link_libraries(wasapi_diagnostic_test PRIVATE audio_engine)

    # Fully automatic observer: records all endpoint notifications, endpoint
    # states/default IDs, Windows endpoint peak meter, and engine health.
    add_executable(wasapi_auto_diagnostic_test wasapi_auto_diagnostic_test.cpp)
    target_link_libraries(wasapi_auto_diagnostic_test PRIVATE audio_engine ole32 uuid propsys)

    if(MSVC)
        target_compile_options(wasapi_smoke_test PRIVATE /W4 /permissive- /EHsc)
        target_compile_options(wasapi_diagnostic_test PRIVATE /W4 /permissive- /EHsc)
        target_compile_options(wasapi_auto_diagnostic_test PRIVATE /W4 /permissive- /EHsc)
    else()
        target_compile_options(wasapi_smoke_test PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(wasapi_diagnostic_test PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(wasapi_auto_diagnostic_test PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()

add_executable(audio_tests audio_tests.cpp)
target_link_libraries(audio_tests PRIVATE audio_engine_headless)
if(MSVC)
    target_compile_options(audio_tests PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(audio_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

# The fader regression suite does not need an audio device or an OS audio backend.
add_executable(miniaudio_fader_tests miniaudio_fader_tests.c)
target_include_directories(miniaudio_fader_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(miniaudio_fader_tests PRIVATE Threads::Threads ${CMAKE_DL_LIBS})
if(UNIX)
    target_link_libraries(miniaudio_fader_tests PRIVATE m)
endif()
if(MSVC)
    target_compile_options(miniaudio_fader_tests PRIVATE /W4 /Od)
else()
    # The single-header implementation is intentionally compiled unoptimized in this
    # tiny arithmetic test target; optimizing all miniaudio backends is unnecessary.
    target_compile_options(miniaudio_fader_tests PRIVATE -Wall -Wextra -Wpedantic -O0)
endif()

if(BUILD_TESTING)
    add_test(NAME audio_engine_tests COMMAND audio_tests)
    add_test(NAME miniaudio_fader_tests COMMAND miniaudio_fader_tests)
endif()
