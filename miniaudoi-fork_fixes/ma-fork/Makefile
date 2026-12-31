# Targets assume gcc or clang on a POSIX host. rt-audit and fuzz need Linux/glibc (ld --wrap, backtrace, fork).
CC      ?= gcc
SAN     := -fsanitize=address,undefined,float-cast-overflow -fno-omit-frame-pointer
SANF    := $(SAN) -fno-sanitize-recover=all
TSAN    := -fsanitize=thread
WRAP    := -Wl,--wrap=malloc,--wrap=calloc,--wrap=realloc,--wrap=free,--wrap=pthread_mutex_lock,--wrap=pthread_cond_wait,--wrap=nanosleep,--wrap=usleep,--wrap=read,--wrap=fread
LIBS    := -lpthread -lm -ldl
INC     := -Ibuild -Iext
EXT     := src/ma_ext.c
MA      := build/miniaudio.c
TONES   := /tmp/rt/tone.wav

.PHONY: header tones warnings win-compile smoke sanitize tsan ext-test ext-binaural ext-resampler ext-softdriver convert size-max pcm-rb-overflow pcm-dynamic-channels pcm-bpf-range backend-size-guards backend-layout-size-guards audio4-size-guards oss-size-guards opensl-size-guards device-cache-size-guards device-enum-capacity coreaudio-tracking-size-guards resource-manager-stream-page-buffer resource-manager-stream-lifecycle-model resource-manager-stream-lifecycle-threads resource-manager-stream-lifecycle-tsan atomic-capabilities decoder-full-decode-growth resource-manager-decoded-buffer-guards node-graph-cache-guards engine-time-conversion-guards node-graph-time-overflow fader-cursor-overflow \
        ext-tsan binaural-tsan resampler-tsan softdriver-tsan rt-audit fuzz check check-tsan clean
header:   ; sh tools/apply-patches.sh
tones:    ; @test -f $(TONES) || (mkdir -p /tmp/rt && cd /tmp/rt && sox -n -r 44100 -c 2 -b 16 tone.wav synth 12 sine 440 sine 660 tremolo 5 && flac -s -f tone.wav -o tone.flac && lame --quiet tone.wav tone.mp3)

warnings: header   ## must stay at zero warnings (library and every extension, C89/C11/C++17)
	cd build && $(CC) -std=gnu89 -Wall -Wextra -pedantic -c miniaudio.c -o /dev/null
	cd build && $(CC) -std=c11 -O2 -Wall -Wextra -Wshadow -Wundef -c miniaudio.c -o /dev/null
	cd build && cp miniaudio.c m.cpp && g++ -std=c++17 -Wall -Wextra -c m.cpp -o /dev/null
	cd build && $(CC) -std=gnu89 -Wall -Wextra -pedantic -I. -I../ext -c ../$(EXT) -o /dev/null
	cd build && $(CC) -std=c11 -O2 -Wall -Wextra -Wshadow -Wconversion -Wno-sign-conversion -I. -I../ext -c ../$(EXT) -o /dev/null
	cd build && cp ../$(EXT) e.cpp && g++ -std=c++17 -Wall -Wextra -I. -I../ext -c e.cpp -o /dev/null
win-compile: header   ## compile check only (MinGW cross compiler); nothing is executed
	cd build && x86_64-w64-mingw32-gcc -std=gnu99 -Wall -Wextra -c miniaudio.c -o /dev/null
	cd build && x86_64-w64-mingw32-gcc -std=gnu99 -Wall -Wextra -I. -I../ext -c ../$(EXT) -o /dev/null
	cd build && x86_64-w64-mingw32-gcc -std=gnu99 -Wall -Wextra -I. -c ../tests/atomic_capabilities.c -o /dev/null

size-max: header    ## MA_SIZE_MAX fallback and preprocessor-safe width (SIZE_MAX + MA_NO_STDINT)
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/size_max_fallback.c -o build/size_max_default $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/size_max_default
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/size_max_fallback.c -o build/size_max_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/size_max_no_stdint

pcm-rb-overflow: header   ## checked PCM frame-to-byte arithmetic and generic RB commit bounds
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/pcm_rb_size_overflow.c -o build/pcm_rb_overflow $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/pcm_rb_overflow
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/pcm_rb_size_overflow.c -o build/pcm_rb_overflow_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/pcm_rb_overflow_no_stdint

pcm-dynamic-channels: header   ## wide BPF arithmetic and dynamic channel-count regression
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/pcm_dynamic_channels.c -o build/pcm_dynamic_channels $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/pcm_dynamic_channels
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_MAX_CHANNELS=32 $(INC) tests/pcm_dynamic_channels.c -o build/pcm_dynamic_channels_cap32 $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/pcm_dynamic_channels_cap32

pcm-bpf-range: header   ## widened BPF and checked public PCM frame-range regression
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/pcm_bpf_range.c -o build/pcm_bpf_range $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/pcm_bpf_range
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/pcm_bpf_range.c -o build/pcm_bpf_range_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/pcm_bpf_range_no_stdint
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_MAX_CHANNELS=32 $(INC) tests/pcm_bpf_range.c -o build/pcm_bpf_range_cap32 $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/pcm_bpf_range_cap32

backend-size-guards: header   ## PulseAudio and JACK backend allocation-size regressions
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/backend_size_guards.c -o build/backend_size_guards $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/backend_size_guards

backend-layout-size-guards: header   ## CoreAudio AudioBufferList layout arithmetic regression
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/backend_layout_size_guards.c -o build/backend_layout_size_guards $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/backend_layout_size_guards
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/backend_layout_size_guards.c -o build/backend_layout_size_guards_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/backend_layout_size_guards_no_stdint

audio4-size-guards: header   ## POSIX audio4 byte/frame size arithmetic regressions
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/audio4_size_guards.c -o build/audio4_size_guards $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/audio4_size_guards
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/audio4_size_guards.c -o build/audio4_size_guards_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/audio4_size_guards_no_stdint

oss-size-guards: header   ## OSS fragment request and PCM range arithmetic regressions
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/oss_size_guards.c -o build/oss_size_guards $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/oss_size_guards
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/oss_size_guards.c -o build/oss_size_guards_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/oss_size_guards_no_stdint

opensl-size-guards: header   ## OpenSL per-period Enqueue, aggregate frame/size and buffer offset arithmetic
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/opensl_size_guards.c -o build/opensl_size_guards $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/opensl_size_guards
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/opensl_size_guards.c -o build/opensl_size_guards_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/opensl_size_guards_no_stdint


device-cache-size-guards: header   ## checked PCM intermediary/cache and generic array allocation sizes
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/device_cache_size_guards.c -o build/device_cache_size_guards $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/device_cache_size_guards
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/device_cache_size_guards.c -o build/device_cache_size_guards_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/device_cache_size_guards_no_stdint

device-enum-capacity: header   ## device enumeration count/capacity and internal failure propagation regressions
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/device_enum_capacity.c -o build/device_enum_capacity $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/device_enum_capacity
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/device_enum_capacity.c -o build/device_enum_capacity_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/device_enum_capacity_no_stdint

coreaudio-tracking-size-guards: header   ## Core Audio global tracker capacity, allocation failure and allocator-ownership regressions
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/coreaudio_tracking_size_guards.c -o build/coreaudio_tracking_size_guards $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/coreaudio_tracking_size_guards
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/coreaudio_tracking_size_guards.c -o build/coreaudio_tracking_size_guards_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/coreaudio_tracking_size_guards_no_stdint

resource-manager-stream-page-buffer: header   ## Resource Manager streaming page-buffer size, offset and decoder cleanup regressions
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/resource_manager_stream_page_buffer.c -o build/resource_manager_stream_page_buffer $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/resource_manager_stream_page_buffer
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/resource_manager_stream_page_buffer.c -o build/resource_manager_stream_page_buffer_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/resource_manager_stream_page_buffer_no_stdint

resource-manager-stream-lifecycle-model: ## deterministic abstract Data Stream lifecycle model (no device, VFS or real worker threads)
	@mkdir -p build
	$(CC) -std=c11 -g -O1 $(SANF) -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wundef -Werror tests/resource_manager_stream_lifecycle_model.c -o build/resource_manager_stream_lifecycle_model $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/resource_manager_stream_lifecycle_model

resource-manager-stream-lifecycle-threads: ## POSIX pthread lifecycle interleavings and single/two-worker stress
	@mkdir -p build
	$(CC) -std=c11 -g -O1 $(SANF) -pthread -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wundef -Werror tests/resource_manager_stream_lifecycle_threads.c -o build/resource_manager_stream_lifecycle_threads $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/resource_manager_stream_lifecycle_threads

resource-manager-stream-lifecycle-tsan: ## ThreadSanitizer run for the POSIX pthread lifecycle model
	@mkdir -p build
	$(CC) -std=c11 -g -O1 $(TSAN) -fno-omit-frame-pointer -pthread -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wundef -Werror tests/resource_manager_stream_lifecycle_threads.c -o build/resource_manager_stream_lifecycle_tsan $(LIBS) && TSAN_OPTIONS=halt_on_error=1 ./build/resource_manager_stream_lifecycle_tsan

ATOMIC_LIBS ?=
atomic-capabilities: header ## report aligned 32/64-bit atomic lock-free capabilities for this runtime
	@mkdir -p build
	$(CC) -std=gnu99 -g -O1 -Wall -Wextra -Wpedantic $(INC) tests/atomic_capabilities.c -o build/atomic_capabilities $(LIBS) $(ATOMIC_LIBS) && ./build/atomic_capabilities

decoder-full-decode-growth: header   ## Decoder full-decode buffer sizing, growth, error propagation and cleanup regressions
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/decoder_full_decode_growth.c -o build/decoder_full_decode_growth $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/decoder_full_decode_growth
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/decoder_full_decode_growth.c -o build/decoder_full_decode_growth_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/decoder_full_decode_growth_no_stdint

resource-manager-decoded-buffer-guards: header   ## Resource Manager fully decoded-buffer sizing, page allocation and ownership cleanup
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/resource_manager_decoded_buffer_guards.c -o build/resource_manager_decoded_buffer_guards $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/resource_manager_decoded_buffer_guards
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/resource_manager_decoded_buffer_guards.c -o build/resource_manager_decoded_buffer_guards_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/resource_manager_decoded_buffer_guards_no_stdint

node-graph-cache-guards: header   ## Node Graph processing cache, heap layout and pre-mix stack overflow guards
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/node_graph_cache_guards.c -o build/node_graph_cache_guards $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/node_graph_cache_guards
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/node_graph_cache_guards.c -o build/node_graph_cache_guards_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/node_graph_cache_guards_no_stdint

engine-time-conversion-guards: header   ## Engine and Sound time conversion overflow and gain-smoothing regressions
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/engine_time_conversion_guards.c -o build/engine_time_conversion_guards $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/engine_time_conversion_guards
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/engine_time_conversion_guards.c -o build/engine_time_conversion_guards_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/engine_time_conversion_guards_no_stdint

node-graph-time-overflow: header   ## Node Graph global/local clock saturation and overflow boundary regressions
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/node_graph_time_overflow.c -o build/node_graph_time_overflow $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/node_graph_time_overflow
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/node_graph_time_overflow.c -o build/node_graph_time_overflow_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/node_graph_time_overflow_no_stdint

fader-cursor-overflow: header   ## Fader signed start-offset, pre-roll and 32-bit cursor overflow regressions
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/fader_cursor_overflow.c -o build/fader_cursor_overflow $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/fader_cursor_overflow
	$(CC) -std=gnu99 -g -O1 $(SANF) -DMA_NO_STDINT $(INC) tests/fader_cursor_overflow.c -o build/fader_cursor_overflow_no_stdint $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/fader_cursor_overflow_no_stdint

smoke: header
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/smoke.c $(MA) -o build/smoke $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/smoke
sanitize: smoke
convert: header      ## format/channel converter properties, NaN/Inf/huge values, float-cast-overflow
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/convert_props.c $(MA) -o build/convert_props $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/convert_props
tsan: header         ## semaphore + resource manager stress (3 known dr_flac CPU-detection races are expected, see README)
	$(CC) -std=gnu99 -g -O1 $(TSAN) $(INC) tests/sem_stress.c $(MA) -o build/sem_tsan $(LIBS) && ./build/sem_tsan

ext-test: header     ## reverb + limiter
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/ext_nodes_test.c $(EXT) $(MA) -o build/ext_test $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/ext_test
ext-binaural: header ## parametric binaural node
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/ext_binaural_test.c $(EXT) $(MA) -o build/ext_binaural $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/ext_binaural
ext-resampler: header tones   ## windowed-sinc resampler vs stock linear
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/ext_resampler_test.c $(EXT) $(MA) -o build/ext_resampler $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/ext_resampler
ext-softdriver: header tones  ## custom callback backend + whole device path
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/ext_softdriver_test.c $(EXT) $(MA) -o build/ext_softdriver $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/ext_softdriver

ext-tsan: header
	$(CC) -std=gnu99 -g -O1 -DEXT_TEST_QUICK $(TSAN) $(INC) tests/ext_nodes_test.c $(EXT) $(MA) -o build/ext_tsan $(LIBS) && ./build/ext_tsan
binaural-tsan: header
	$(CC) -std=gnu99 -g -O1 $(TSAN) $(INC) tests/ext_binaural_test.c $(EXT) $(MA) -o build/binaural_tsan $(LIBS) && ./build/binaural_tsan
resampler-tsan: header tones
	$(CC) -std=gnu99 -g -O1 $(TSAN) $(INC) tests/ext_resampler_threads.c $(EXT) $(MA) -o build/resampler_tsan $(LIBS) && ./build/resampler_tsan
softdriver-tsan: header tones
	$(CC) -std=gnu99 -g -O1 $(TSAN) $(INC) tests/ext_softdriver_test.c $(EXT) $(MA) -o build/softdriver_tsan $(LIBS) && ./build/softdriver_tsan

rt-audit: header tones   ## counts malloc/lock/sleep/file reads on the audio thread (zero expected in every scenario)
	$(CC) -std=gnu99 -g -O2 -fno-omit-frame-pointer -no-pie -rdynamic $(INC) tests/rt_audit.c $(EXT) $(MA) -o build/rt_audit $(WRAP) $(LIBS)
	for s in 1 3 5 9 17 35 63 65 129 163 297 511; do ./build/rt_audit $$s build/rt_$$s.txt && printf "%-4s" $$s && head -1 build/rt_$$s.txt | sed 's/SUMMARY scenarios=[0-9]* blocks=3400 //; s/end_callbacks=[0-9]*//'; done
fuzz: header
	$(CC) -std=gnu99 -g -O1 $(SANF) $(INC) tests/fuzz_decoders.c $(MA) -o build/fuzz $(LIBS)
	@echo "usage: ASAN_OPTIONS=abort_on_error=1:detect_leaks=0 build/fuzz <file> <iterations> <mode 0=auto 1=wav 2=flac 3=mp3> <seed>"

check: warnings size-max pcm-rb-overflow pcm-dynamic-channels pcm-bpf-range backend-size-guards backend-layout-size-guards audio4-size-guards oss-size-guards opensl-size-guards device-cache-size-guards device-enum-capacity coreaudio-tracking-size-guards resource-manager-stream-page-buffer resource-manager-stream-lifecycle-model resource-manager-stream-lifecycle-threads atomic-capabilities decoder-full-decode-growth resource-manager-decoded-buffer-guards node-graph-cache-guards engine-time-conversion-guards node-graph-time-overflow fader-cursor-overflow sanitize convert ext-test ext-binaural ext-resampler ext-softdriver          ## everything that runs on a POSIX host
check-tsan: tsan ext-tsan binaural-tsan resampler-tsan softdriver-tsan resource-manager-stream-lifecycle-tsan
clean:    ; rm -rf build
