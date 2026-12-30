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

.PHONY: header tones warnings win-compile smoke sanitize tsan ext-test ext-binaural ext-resampler ext-softdriver convert size-max-preprocessor pcm-rb-checked-bytes delay-bpf-size pcm-frame-range heap-layout-checked dsp-frame-range channel-converter-range data-converter-range data-converter-partial-progress resampler-custom-backend-count-guard decoder-cache-progress-seek linear-resampler-frame-range paged-audio-buffer-cursor resource-manager-decoded-page-progress resource-manager-decoder-lifecycle \
        ext-tsan binaural-tsan resampler-tsan softdriver-tsan rt-audit fuzz check check-tsan clean
header:   ; sh tools/apply-patches.sh

size-max-preprocessor: header  ## Regression: SIZE_MAX may be a cast expression in preprocessor conditions
	$(CC) -std=gnu89 -Wall -Wextra -pedantic $(INC) tests/size_max_preprocessor.c -o build/size_max_preprocessor
	./build/size_max_preprocessor
	$(CC) -std=gnu89 -Wall -Wextra -pedantic -DMA_USE_STDINT $(INC) tests/size_max_preprocessor.c -o build/size_max_preprocessor_stdint
	./build/size_max_preprocessor_stdint

pcm-rb-checked-bytes: header  ## Frame-to-byte overflow and ring-buffer capacity regression
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/pcm_rb_checked_bytes.c $(MA) -o build/pcm_rb_checked_bytes $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/pcm_rb_checked_bytes

delay-bpf-size: header  ## Wide bytes-per-frame, dynamic-channel and Delay allocation regression
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/delay_bpf_size.c $(MA) -o build/delay_bpf_size $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/delay_bpf_size
	$(CC) -std=gnu99 -g -O1 $(SAN) -DMA_MAX_CHANNELS=32 $(INC) tests/delay_bpf_size.c $(MA) -o build/delay_bpf_size_max32 $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/delay_bpf_size_max32

pcm-frame-range: header  ## Checked PCM frame-to-byte ranges in copy/silence/pointer-offset helpers
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/pcm_frame_range.c $(MA) -o build/pcm_frame_range $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/pcm_frame_range

heap-layout-checked: header  ## Checked DSP heap layouts, nested-size overflow and Pink Noise alignment
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/heap_layout_checked.c -o build/heap_layout_checked $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/heap_layout_checked
	$(CC) -std=gnu99 -g -O1 $(SAN) -DMA_MAX_CHANNELS=32 $(INC) tests/heap_layout_checked.c -o build/heap_layout_checked_max32 $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/heap_layout_checked_max32

dsp-frame-range: header  ## Checked DSP filter, panner and fader PCM frame ranges
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/dsp_frame_range.c -o build/dsp_frame_range $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/dsp_frame_range

channel-converter-range: header  ## Checked channel-converter frame ranges and NULL-input silence behavior
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/channel_converter_range.c -o build/channel_converter_range $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/channel_converter_range

data-converter-range: header  ## Checked data-converter frame spans, stack capacities and seek semantics
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/data_converter_frame_range.c -o build/data_converter_frame_range $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/data_converter_frame_range

data-converter-partial-progress: header  ## Preserve Data Converter progress when a custom resampler reports an error
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/data_converter_partial_progress.c -o build/data_converter_partial_progress $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/data_converter_partial_progress

resampler-custom-backend-count-guard: header  ## Reject custom resamplers that report more frames than their supplied capacities
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/resampler_custom_backend_count_guard.c -o build/resampler_custom_backend_count_guard $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/resampler_custom_backend_count_guard

decoder-cache-progress-seek: header  ## Preserve decoder data and resampler progress across source errors, cache read-ahead and seeks
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/decoder_cache_progress_seek.c -o build/decoder_cache_progress_seek $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/decoder_cache_progress_seek

linear-resampler-frame-range: header  ## Checked linear-resampler input/output spans, zero-capacity and NULL-buffer semantics
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/linear_resampler_frame_range.c -o build/linear_resampler_frame_range $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/linear_resampler_frame_range

data-source-audio-buffer-range: header  ## Checked data-source seek discard, AudioBufferRef offsets and allocation sizes
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/data_source_audio_buffer_range.c -o build/data_source_audio_buffer_range $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/data_source_audio_buffer_range

paged-audio-buffer-cursor: header  ## Checked 64-bit paged-buffer cursors, length overflow, seek atomicity and partial reads
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/paged_audio_buffer_cursor.c -o build/paged_audio_buffer_cursor $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/paged_audio_buffer_cursor

resource-manager-decoded-page-progress: header  ## Resource Manager decoded page partial-progress, over-report and cleanup ownership
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/resource_manager_decoded_page_progress.c -o build/resource_manager_decoded_page_progress $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/resource_manager_decoded_page_progress

resource-manager-decoder-lifecycle: header  ## Resource Manager decoder lifetime, VFS close and decoded-buffer allocation failure
	$(CC) -std=gnu99 -g -O1 $(SAN) $(INC) tests/resource_manager_decoder_lifecycle.c -o build/resource_manager_decoder_lifecycle $(LIBS) && ASAN_OPTIONS=detect_leaks=0 ./build/resource_manager_decoder_lifecycle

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

check: size-max-preprocessor pcm-rb-checked-bytes delay-bpf-size pcm-frame-range heap-layout-checked dsp-frame-range channel-converter-range data-converter-range data-converter-partial-progress resampler-custom-backend-count-guard decoder-cache-progress-seek linear-resampler-frame-range data-source-audio-buffer-range paged-audio-buffer-cursor resource-manager-decoded-page-progress resource-manager-decoder-lifecycle warnings sanitize convert ext-test ext-binaural ext-resampler ext-softdriver          ## everything that runs on a POSIX host
check-tsan: tsan ext-tsan binaural-tsan resampler-tsan softdriver-tsan
clean:    ; rm -rf build
