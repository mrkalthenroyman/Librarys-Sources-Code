#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_RESOURCE_MANAGER
#include "miniaudio.h"

#include <stdio.h>
#include <string.h>

static ma_uint32 g_checkCount = 0;

#define CHECK(id, condition) do { \
    g_checkCount += 1; \
    if (!(condition)) { \
        printf("FAIL: check %u at line %d\n", (unsigned int)(id), __LINE__); \
        return (id); \
    } \
} while (0)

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
    return framesToRead < frameCount ? MA_AT_END : MA_SUCCESS;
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

static int test_global_time_boundary(void)
{
    ma_node_graph graph;
    ma_node_graph_config graphConfig;
    ma_data_source_config sourceConfig;
    ma_data_source_node_config sourceNodeConfig;
    ma_data_source_node sourceNode;
    test_source source;
    float framesOut[16];
    ma_uint64 framesRead;
    ma_uint64 maxValue = ~(ma_uint64)0;
    ma_result result;

    graphConfig = ma_node_graph_config_init(2);
    graphConfig.preMixStackSizeInBytes = 1024;
    result = ma_node_graph_init(&graphConfig, NULL, &graph);
    CHECK(1, result == MA_SUCCESS);

    MA_ZERO_OBJECT(&source);
    source.remainingFrames = 64;
    sourceConfig = ma_data_source_config_init();
    sourceConfig.vtable = &g_testSourceVTable;
    result = ma_data_source_init(&sourceConfig, (ma_data_source*)&source);
    CHECK(2, result == MA_SUCCESS);

    sourceNodeConfig = ma_data_source_node_config_init((ma_data_source*)&source);
    result = ma_data_source_node_init(&graph, &sourceNodeConfig, NULL, &sourceNode);
    CHECK(3, result == MA_SUCCESS);

    result = ma_node_attach_output_bus(&sourceNode, 0, ma_node_graph_get_endpoint(&graph), 0);
    CHECK(4, result == MA_SUCCESS);

    result = ma_node_graph_set_time(&graph, maxValue - 4);
    CHECK(5, result == MA_SUCCESS);

    framesRead = 0;
    result = ma_node_graph_read_pcm_frames(&graph, framesOut, 8, &framesRead);
    CHECK(6, result == MA_SUCCESS && framesRead == 4);
    CHECK(7, source.remainingFrames == 60);
    CHECK(8, ma_node_graph_get_time(&graph) == maxValue);

    framesRead = 99;
    result = ma_node_graph_read_pcm_frames(&graph, framesOut, 8, &framesRead);
    CHECK(9, result == MA_SUCCESS && framesRead == 0);
    CHECK(10, source.remainingFrames == 60);

    ma_data_source_node_uninit(&sourceNode, NULL);
    ma_data_source_uninit((ma_data_source*)&source);
    ma_node_graph_uninit(&graph, NULL);
    return 0;
}

static int test_local_time_boundary(void)
{
    ma_node_graph graph;
    ma_node_graph_config graphConfig;
    ma_data_source_config sourceConfig;
    ma_data_source_node_config sourceNodeConfig;
    ma_data_source_node sourceNode;
    test_source source;
    float framesOut[16];
    ma_uint64 framesRead;
    ma_uint32 sourceFramesRead;
    ma_uint64 maxValue = ~(ma_uint64)0;
    ma_result result;

    graphConfig = ma_node_graph_config_init(2);
    graphConfig.preMixStackSizeInBytes = 1024;
    result = ma_node_graph_init(&graphConfig, NULL, &graph);
    CHECK(11, result == MA_SUCCESS);

    MA_ZERO_OBJECT(&source);
    source.remainingFrames = 64;
    sourceConfig = ma_data_source_config_init();
    sourceConfig.vtable = &g_testSourceVTable;
    result = ma_data_source_init(&sourceConfig, (ma_data_source*)&source);
    CHECK(12, result == MA_SUCCESS);

    sourceNodeConfig = ma_data_source_node_config_init((ma_data_source*)&source);
    result = ma_data_source_node_init(&graph, &sourceNodeConfig, NULL, &sourceNode);
    CHECK(13, result == MA_SUCCESS);

    result = ma_node_attach_output_bus(&sourceNode, 0, ma_node_graph_get_endpoint(&graph), 0);
    CHECK(14, result == MA_SUCCESS);

    result = ma_node_graph_set_time(&graph, 100);
    CHECK(15, result == MA_SUCCESS);
    result = ma_node_set_time((ma_node*)&sourceNode, maxValue - 4);
    CHECK(16, result == MA_SUCCESS);

    framesRead = 0;
    result = ma_node_graph_read_pcm_frames(&graph, framesOut, 8, &framesRead);
    printf("NODE_GRAPH_LOCAL_CLOCK_DIAG result=%d framesRead=%llu sourceRemaining=%llu sourceLocalTime=%llu graphTime=%llu\n",
        (int)result,
        (unsigned long long)framesRead,
        (unsigned long long)source.remainingFrames,
        (unsigned long long)ma_node_get_time((ma_node*)&sourceNode),
        (unsigned long long)ma_node_graph_get_time(&graph));
    CHECK(17, result == MA_SUCCESS && framesRead == 8); /* The graph pads the source's unavailable tail with silence. */
    CHECK(18, source.remainingFrames == 60);
    CHECK(19, ma_node_get_time((ma_node*)&sourceNode) == maxValue);

    framesRead = 99;
    result = ma_node_graph_read_pcm_frames(&graph, framesOut, 8, &framesRead);
    CHECK(20, result == MA_SUCCESS && framesRead == 8); /* The parent graph continues with silence after the source clock saturates. */
    CHECK(21, source.remainingFrames == 60);

    sourceFramesRead = 99;
    result = ma_node_read_pcm_frames((ma_node*)&sourceNode, 0, framesOut, 8, &sourceFramesRead, ma_node_graph_get_time(&graph));
    CHECK(22, result == MA_SUCCESS && sourceFramesRead == 0 && source.remainingFrames == 60);

    ma_data_source_node_uninit(&sourceNode, NULL);
    ma_data_source_uninit((ma_data_source*)&source);
    ma_node_graph_uninit(&graph, NULL);
    return 0;
}

static int test_saturating_local_clock_helper(void)
{
    ma_node_base nodeBase;
    ma_uint64 maxValue = ~(ma_uint64)0;

    MA_ZERO_OBJECT(&nodeBase);
    ma_node_set_time((ma_node*)&nodeBase, maxValue - 2);
    ma_node_advance_local_time_saturating(&nodeBase, 5);
    CHECK(23, ma_node_get_time((ma_node*)&nodeBase) == maxValue);

    ma_node_advance_local_time_saturating(&nodeBase, 1);
    CHECK(24, ma_node_get_time((ma_node*)&nodeBase) == maxValue);
    return 0;
}

int main(void)
{
    int result;

    result = test_global_time_boundary();
    if (result != 0) return result;
    result = test_local_time_boundary();
    if (result != 0) return result;
    result = test_saturating_local_clock_helper();
    if (result != 0) return result;

    printf("NODE_GRAPH_TIME_OVERFLOW_RESULT=PASS checks=%u\n", (unsigned int)g_checkCount);
    return 0;
}
