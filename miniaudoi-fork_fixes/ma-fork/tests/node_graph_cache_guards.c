#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#include "miniaudio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static ma_uint32 g_checkCount = 0;

#define CHECK(id, condition) do { \
    g_checkCount += 1; \
    if (!(condition)) { \
        printf("FAIL: check %u at line %d\n", (unsigned int)(id), __LINE__); \
        return (id); \
    } \
} while (0)

static void test_node_process(ma_node* pNode, const float** ppFramesIn, ma_uint32* pFrameCountIn, float** ppFramesOut, ma_uint32* pFrameCountOut)
{
    (void)pNode;
    (void)ppFramesIn;
    (void)pFrameCountIn;
    (void)ppFramesOut;
    (void)pFrameCountOut;
}

static const ma_node_vtable g_testNodeVTable =
{
    test_node_process,
    NULL,
    MA_NODE_BUS_COUNT_UNKNOWN,
    MA_NODE_BUS_COUNT_UNKNOWN,
    0
};

typedef struct
{
    ma_data_source_base base;
    ma_uint64 remainingFrames;
} test_source;

static ma_result test_source_read(ma_data_source* pDataSource, void* pFramesOut, ma_uint64 frameCount, ma_uint64* pFramesRead)
{
    test_source* pSource = (test_source*)pDataSource;
    ma_uint64 framesToRead = pSource->remainingFrames;

    if (framesToRead > frameCount) {
        framesToRead = frameCount;
    }

    if (pFramesRead != NULL) {
        *pFramesRead = framesToRead;
    }

    if (pFramesOut != NULL && framesToRead > 0) {
        memset(pFramesOut, 0, (size_t)framesToRead * 2 * sizeof(float));
    }

    pSource->remainingFrames -= framesToRead;
    if (framesToRead < frameCount) {
        return MA_AT_END;
    }

    return MA_SUCCESS;
}

static ma_result test_source_get_data_format(ma_data_source* pDataSource, ma_format* pFormat, ma_uint32* pChannels, ma_uint32* pSampleRate, ma_channel* pChannelMap, size_t channelMapCap)
{
    (void)pDataSource;
    (void)pChannelMap;
    (void)channelMapCap;

    if (pFormat != NULL) {
        *pFormat = ma_format_f32;
    }
    if (pChannels != NULL) {
        *pChannels = 2;
    }
    if (pSampleRate != NULL) {
        *pSampleRate = 48000;
    }

    return MA_SUCCESS;
}

static const ma_data_source_vtable g_testSourceVTable =
{
    test_source_read,
    NULL,
    test_source_get_data_format,
    NULL,
    NULL,
    NULL,
    0
};

static int test_checked_size_helpers(void)
{
    size_t value;
    ma_result result;

    value = 0;
    result = ma_node_graph_size_add_checked(100, 50, &value);
    CHECK(1, result == MA_SUCCESS && value == 150);

    value = (size_t)0x12345678;
    result = ma_node_graph_size_add_checked((size_t)MA_SIZE_MAX, 1, &value);
    CHECK(2, result == MA_TOO_BIG && value == (size_t)0x12345678);

    result = ma_node_graph_size_align_checked(9, 8, &value);
    CHECK(3, result == MA_SUCCESS && value == 16);

    value = (size_t)0x12345678;
    result = ma_node_graph_size_align_checked((size_t)MA_SIZE_MAX, 8, &value);
    CHECK(4, result == MA_TOO_BIG && value == (size_t)0x12345678);

    result = ma_node_graph_size_align_checked(9, 3, &value);
    CHECK(5, result == MA_INVALID_ARGS);

    return 0;
}

static int test_stack_size_and_allocator(void)
{
    size_t allocationSize;
    ma_stack* pStack;
    void* p0;
    void* p1;
    ma_result result;

    allocationSize = 0;
    result = ma_stack_get_allocation_size(64, &allocationSize);
    CHECK(6, result == MA_SUCCESS && allocationSize == sizeof(ma_stack) - sizeof(((ma_stack*)0)->_data) + 64);

    allocationSize = (size_t)0x12345678;
    result = ma_stack_get_allocation_size((size_t)MA_SIZE_MAX, &allocationSize);
    CHECK(7, result == MA_TOO_BIG && allocationSize == (size_t)0x12345678);

    result = ma_stack_get_allocation_size(0, &allocationSize);
    CHECK(8, result == MA_INVALID_ARGS);

    pStack = ma_stack_init(64, NULL);
    CHECK(9, pStack != NULL);

    p0 = ma_stack_alloc(pStack, 8);
    CHECK(10, p0 != NULL && pStack->offset == sizeof(ma_uintptr) + sizeof(size_t));

    p1 = ma_stack_alloc(pStack, 128);
    CHECK(11, p1 == NULL && pStack->offset == sizeof(ma_uintptr) + sizeof(size_t));

    ma_stack_free(pStack, p0);
    CHECK(12, pStack->offset == 0);

    pStack->offset = (size_t)MA_SIZE_MAX;
    p0 = ma_stack_alloc(pStack, 1);
    CHECK(13, p0 == NULL);

    ma_stack_uninit(pStack, NULL);
    return 0;
}

static int test_node_graph_size_helpers(void)
{
    size_t sizeInBytes;
    size_t expectedSize;
    ma_result expectedResult;
    ma_result result;

    sizeInBytes = 0;
    result = ma_node_graph_get_processing_cache_size(480, 2, &sizeInBytes);
    CHECK(14, result == MA_SUCCESS && sizeInBytes == (size_t)3840);

    sizeInBytes = (size_t)0x12345678;
    result = ma_node_graph_get_processing_cache_size(480, 0, &sizeInBytes);
    CHECK(15, result == MA_INVALID_ARGS && sizeInBytes == (size_t)0x12345678);

    result = ma_node_graph_get_processing_cache_size(480, 256, &sizeInBytes);
    CHECK(16, result == MA_INVALID_ARGS && sizeInBytes == (size_t)0x12345678);

    sizeInBytes = (size_t)0x12345678;
    result = ma_node_graph_get_processing_cache_size((ma_uint32)-1, 255, &sizeInBytes);
    if (sizeof(size_t) < 8) {
        expectedResult = MA_TOO_BIG;
        expectedSize = (size_t)0x12345678;
    } else {
        expectedResult = MA_SUCCESS;
        expectedSize = (size_t)((ma_uint64)0xFFFFFFFF * 255 * sizeof(float));
    }
    CHECK(17, result == expectedResult && sizeInBytes == expectedSize);

    result = ma_node_graph_get_default_pre_mix_stack_size(2, &sizeInBytes);
    CHECK(18, result == MA_SUCCESS && sizeInBytes == (size_t)1048576);

    sizeInBytes = (size_t)0x12345678;
    result = ma_node_graph_get_default_pre_mix_stack_size(0, &sizeInBytes);
    CHECK(19, result == MA_INVALID_ARGS && sizeInBytes == (size_t)0x12345678);

    result = ma_node_graph_get_default_pre_mix_stack_size(256, &sizeInBytes);
    CHECK(20, result == MA_INVALID_ARGS && sizeInBytes == (size_t)0x12345678);

    return 0;
}

static int test_node_bus_channel_validation(void)
{
    ma_node_config config;
    ma_uint32 inputChannels[2] = {2, 6};
    ma_uint32 outputChannels[1] = {2};
    ma_uint32 inputBusCount;
    ma_uint32 outputBusCount;
    ma_result result;

    config = ma_node_config_init();
    config.vtable = &g_testNodeVTable;
    config.inputBusCount = 2;
    config.outputBusCount = 1;
    config.pInputChannels = inputChannels;
    config.pOutputChannels = outputChannels;

    result = ma_node_translate_bus_counts(&config, &inputBusCount, &outputBusCount);
    CHECK(21, result == MA_SUCCESS && inputBusCount == 2 && outputBusCount == 1);

    inputChannels[1] = 256;
    result = ma_node_translate_bus_counts(&config, &inputBusCount, &outputBusCount);
    CHECK(22, result == MA_INVALID_ARGS);

    inputChannels[1] = 0;
    result = ma_node_translate_bus_counts(&config, &inputBusCount, &outputBusCount);
    CHECK(23, result == MA_INVALID_ARGS);

    inputChannels[1] = 6;
    outputChannels[0] = 256;
    result = ma_node_translate_bus_counts(&config, &inputBusCount, &outputBusCount);
    CHECK(24, result == MA_INVALID_ARGS);

    return 0;
}

static int test_node_heap_layout_and_processing_cache(void)
{
    ma_node_graph graph;
    ma_node_graph_config graphConfig;
    ma_node_config nodeConfig;
    ma_uint32 inputChannels[3] = {2, 2, 2};
    ma_uint32 outputChannels[1] = {2};
    ma_uint32 maxInputChannels[MA_MAX_NODE_BUS_COUNT];
    ma_uint32 maxOutputChannels[MA_MAX_NODE_BUS_COUNT];
    ma_uint32 iBus;
    ma_node_heap_layout heapLayout;
    ma_node_graph graphInstance;
    ma_data_source_config sourceConfig;
    ma_data_source_node_config sourceNodeConfig;
    ma_data_source_node sourceNode;
    test_source source;
    float framesOut[16];
    ma_uint64 framesRead;
    ma_result expectedResult;
    ma_result result;

    MA_ZERO_OBJECT(&graph);
    graph.processingSizeInFrames = 480;

    nodeConfig = ma_node_config_init();
    nodeConfig.vtable = &g_testNodeVTable;
    nodeConfig.inputBusCount = 3;
    nodeConfig.outputBusCount = 1;
    nodeConfig.pInputChannels = inputChannels;
    nodeConfig.pOutputChannels = outputChannels;

    result = ma_node_get_heap_layout(&graph, &nodeConfig, &heapLayout);
    CHECK(25, result == MA_SUCCESS && heapLayout.sizeInBytes > 0 && heapLayout.cachedDataOffset != MA_SIZE_MAX);

    graphConfig = ma_node_graph_config_init(2);
    graphConfig.processingSizeInFrames = 64;
    graphConfig.preMixStackSizeInBytes = 1024;
    result = ma_node_graph_init(&graphConfig, NULL, &graphInstance);
    CHECK(26, result == MA_SUCCESS && graphInstance.pProcessingCache != NULL && graphInstance.pPreMixStack != NULL);

    MA_ZERO_OBJECT(&source);
    source.remainingFrames = 64;
    sourceConfig = ma_data_source_config_init();
    sourceConfig.vtable = &g_testSourceVTable;
    result = ma_data_source_init(&sourceConfig, (ma_data_source*)&source);
    CHECK(27, result == MA_SUCCESS);

    sourceNodeConfig = ma_data_source_node_config_init((ma_data_source*)&source);
    result = ma_data_source_node_init(&graphInstance, &sourceNodeConfig, NULL, &sourceNode);
    CHECK(28, result == MA_SUCCESS);

    result = ma_node_attach_output_bus(&sourceNode, 0, ma_node_graph_get_endpoint(&graphInstance), 0);
    CHECK(29, result == MA_SUCCESS);

    framesRead = 0;
    result = ma_node_graph_read_pcm_frames(&graphInstance, framesOut, 3, &framesRead);
    CHECK(30, result == MA_SUCCESS && framesRead == 3);
    CHECK(31, graphInstance.processingCacheFramesRemaining == 61 && source.remainingFrames == 0);

    result = ma_node_graph_read_pcm_frames(&graphInstance, framesOut, 5, &framesRead);
    CHECK(32, result == MA_SUCCESS && framesRead == 5);
    CHECK(33, graphInstance.processingCacheFramesRemaining == 56);

    ma_data_source_node_uninit(&sourceNode, NULL);
    ma_data_source_uninit((ma_data_source*)&source);
    ma_node_graph_uninit(&graphInstance, NULL);

    graphConfig.channels = 256;
    result = ma_node_graph_init(&graphConfig, NULL, &graphInstance);
    CHECK(34, result == MA_INVALID_ARGS);

    graphConfig.channels = 0;
    result = ma_node_graph_init(&graphConfig, NULL, &graphInstance);
    CHECK(35, result == MA_INVALID_ARGS);

    result = ma_node_graph_init(NULL, NULL, &graphInstance);
    CHECK(36, result == MA_INVALID_ARGS);

    /* Exercise a large but valid Node Graph layout. This exceeds size_t on 32-bit but fits on 64-bit. */
    for (iBus = 0; iBus < MA_MAX_NODE_BUS_COUNT; iBus += 1) {
        maxInputChannels[iBus] = 255;
        maxOutputChannels[iBus] = 255;
    }

    MA_ZERO_OBJECT(&graph);
    graph.processingSizeInFrames = 0xFFFF;
    nodeConfig = ma_node_config_init();
    nodeConfig.vtable = &g_testNodeVTable;
    nodeConfig.inputBusCount = MA_MAX_NODE_BUS_COUNT;
    nodeConfig.outputBusCount = MA_MAX_NODE_BUS_COUNT;
    nodeConfig.pInputChannels = maxInputChannels;
    nodeConfig.pOutputChannels = maxOutputChannels;

    result = ma_node_get_heap_layout(&graph, &nodeConfig, &heapLayout);
    expectedResult = (sizeof(size_t) < 8) ? MA_TOO_BIG : MA_SUCCESS;
    CHECK(37, result == expectedResult && (expectedResult != MA_SUCCESS || heapLayout.sizeInBytes > (size_t)0xFFFFFFFFU));

    return 0;
}

int main(void)
{
    int result;

    result = test_checked_size_helpers();
    if (result != 0) return result;
    result = test_stack_size_and_allocator();
    if (result != 0) return result;
    result = test_node_graph_size_helpers();
    if (result != 0) return result;
    result = test_node_bus_channel_validation();
    if (result != 0) return result;
    result = test_node_heap_layout_and_processing_cache();
    if (result != 0) return result;

    printf("NODE_GRAPH_CACHE_GUARDS_RESULT=PASS checks=%u\n", (unsigned int)g_checkCount);
    return 0;
}
