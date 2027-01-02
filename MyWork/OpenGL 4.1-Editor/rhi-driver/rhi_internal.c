/*
 * rhi_internal.h - Backend VTable interface (Internal only)
 *
 * Included ONLY by rhi.c and backend implementations under backends/.
 * Engine code must include only rhi.h.
 *
 * Note: Convenience wrappers (rhi_transition_textures / rhi_transition_buffers)
 * are dispatched in rhi.c by forwarding to resource_barrier; they are
 * intentionally omitted from RHI_VTable.
 */

#ifndef ENGINE_RHI_INTERNAL_H_
#define ENGINE_RHI_INTERNAL_H_

#include "rhi.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RHI_VTable {
    RHI_BackendType type;

    void (*destroy)(RHI_Device *device);
    RHI_Result (*resize)(RHI_Device *device, uint32_t width, uint32_t height);
    RHI_Result (*begin_frame)(RHI_Device *device);
    RHI_Result (*end_frame)(RHI_Device *device);
    RHI_Result (*present)(RHI_Device *device);

    RHI_Buffer (*create_buffer)(RHI_Device *device, const RHI_BufferDesc *desc);
    void (*destroy_buffer)(RHI_Device *device, RHI_Buffer buffer);
    RHI_Result (*update_buffer)(RHI_Device *device, RHI_Buffer buffer, size_t offset, const void *data, size_t size);

    RHI_Texture (*create_texture)(RHI_Device *device, const RHI_TextureDesc *desc);
    void (*destroy_texture)(RHI_Device *device, RHI_Texture texture);
    RHI_Result (*update_texture)(RHI_Device *device, RHI_Texture texture, const RHI_TextureRegion *region, const void *data, size_t row_pitch, size_t slice_pitch);

    RHI_Sampler (*create_sampler)(RHI_Device *device, const RHI_SamplerDesc *desc);
    void (*destroy_sampler)(RHI_Device *device, RHI_Sampler sampler);

    RHI_Shader (*create_shader)(RHI_Device *device, const RHI_ShaderDesc *desc);
    void (*destroy_shader)(RHI_Device *device, RHI_Shader shader);

    RHI_Pipeline (*create_pipeline)(RHI_Device *device, const RHI_PipelineDesc *desc);
    void (*destroy_pipeline)(RHI_Device *device, RHI_Pipeline pipeline);

    RHI_RenderTarget (*create_render_target)(RHI_Device *device, const RHI_RenderTargetDesc *desc);
    void (*destroy_render_target)(RHI_Device *device, RHI_RenderTarget target);

    RHI_BindGroup (*create_bind_group)(RHI_Device *device, const RHI_BindGroupDesc *desc);
    void (*destroy_bind_group)(RHI_Device *device, RHI_BindGroup group);

    void (*begin_pass)(RHI_Device *device, const RHI_PassDesc *desc);
    void (*end_pass)(RHI_Device *device);

    void (*set_pipeline)(RHI_Device *device, RHI_Pipeline pipeline);
    void (*set_bind_group)(RHI_Device *device, uint32_t set_index, RHI_BindGroup group, uint32_t dynamic_offset_count, const uint32_t *dynamic_offsets);
    void (*push_constants)(RHI_Device *device, uint32_t stages, uint32_t offset, uint32_t size, const void *data);
    void (*set_vertex_buffer)(RHI_Device *device, uint32_t slot, RHI_Buffer buffer, size_t offset);
    void (*set_index_buffer)(RHI_Device *device, RHI_Buffer buffer, RHI_IndexType type, size_t offset);
    void (*set_viewport)(RHI_Device *device, const RHI_Viewport *viewport);
    void (*set_scissor)(RHI_Device *device, const RHI_Rect *scissor);

    void (*draw)(RHI_Device *device, uint32_t vertex_count, uint32_t instance_count, uint32_t first_vertex, uint32_t first_instance);
    void (*draw_indirect)(RHI_Device *device, RHI_Buffer indirect_buffer, size_t offset, uint32_t draw_count, uint32_t stride);
    void (*draw_indexed)(RHI_Device *device, uint32_t index_count, uint32_t instance_count, uint32_t first_index, int32_t vertex_offset, uint32_t first_instance);
    void (*draw_indexed_indirect)(RHI_Device *device, RHI_Buffer indirect_buffer, size_t offset, uint32_t draw_count, uint32_t stride);
    void (*dispatch_compute)(RHI_Device *device, uint32_t group_x, uint32_t group_y, uint32_t group_z);

    void (*memory_barrier)(RHI_Device *device, uint32_t barrier_flags);
    void (*resource_barrier)(
        RHI_Device *device,
        uint32_t texture_barrier_count,
        const RHI_TextureBarrier *texture_barriers,
        uint32_t buffer_barrier_count,
        const RHI_BufferBarrier *buffer_barriers
    );
} RHI_VTable;

struct RHI_Device {
    const RHI_VTable *vtable;
    RHI_Capabilities caps;
    RHI_LogCallback log_callback;
    void *log_user_data;
    void *backend_state;
};

static inline void rhi_log(const RHI_Device *device, RHI_LogLevel level, const char *message) {
    if (device != NULL && device->log_callback != NULL && message != NULL) {
        device->log_callback(level, message, device->log_user_data);
    }
}

/* Backend constructors (declared conditionally when enabled, or always visible if unguarded) */
#if defined(RHI_ENABLE_OPENGL) || !defined(RHI_INTERNAL_STRICT_BACKEND_DECLS)
RHI_Result rhi_opengl_create(const RHI_DeviceDesc *desc, RHI_Device **out_device);
#endif
#if defined(RHI_ENABLE_VULKAN) || !defined(RHI_INTERNAL_STRICT_BACKEND_DECLS)
RHI_Result rhi_vulkan_create(const RHI_DeviceDesc *desc, RHI_Device **out_device);
#endif
#if defined(RHI_ENABLE_D3D12) || !defined(RHI_INTERNAL_STRICT_BACKEND_DECLS)
RHI_Result rhi_d3d12_create(const RHI_DeviceDesc *desc, RHI_Device **out_device);
#endif
#if defined(RHI_ENABLE_METAL) || !defined(RHI_INTERNAL_STRICT_BACKEND_DECLS)
RHI_Result rhi_metal_create(const RHI_DeviceDesc *desc, RHI_Device **out_device);
#endif

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_RHI_INTERNAL_H_ */