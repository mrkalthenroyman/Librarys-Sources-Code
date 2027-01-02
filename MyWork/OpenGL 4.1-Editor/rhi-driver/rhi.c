/*
 * rhi.c - Unified RHI dispatcher and argument validation (C11)
 *
 * Routes public rhi_* calls to the active backend VTable while validating
 * arguments and handles centrally so individual backends stay clean.
 *
 * Compile-time backend switches (define 1 to enable linking that backend):
 *   RHI_ENABLE_OPENGL
 *   RHI_ENABLE_VULKAN
 *   RHI_ENABLE_D3D12
 *   RHI_ENABLE_METAL
 */

#include "rhi_internal.h"

#include <stddef.h>

/* =========================================================================
 * Internal Helpers
 * ========================================================================= */

static bool rhi_has_vtable(const RHI_Device *device) {
    return device != NULL && device->vtable != NULL;
}

static bool rhi_is_valid_shader_stage(RHI_ShaderStage stage) {
    return stage == RHI_SHADER_VERTEX ||
           stage == RHI_SHADER_FRAGMENT ||
           stage == RHI_SHADER_COMPUTE;
}

static bool rhi_is_valid_sample_count(uint32_t samples) {
    return samples == 0u || samples == 1u || samples == 2u ||
           samples == 4u || samples == 8u || samples == 16u;
}

static void rhi_log_debug_warn(const RHI_Device *device, const char *message) {
    if (device != NULL && device->log_callback != NULL && message != NULL) {
        device->log_callback(RHI_LOG_WARNING, message, device->log_user_data);
    }
}

static RHI_Result rhi_try_create_backend(
    RHI_BackendType type,
    const RHI_DeviceDesc *desc,
    RHI_Device **out_device
) {
    switch (type) {
    case RHI_BACKEND_OPENGL:
#if defined(RHI_ENABLE_OPENGL)
        return rhi_opengl_create(desc, out_device);
#else
        (void)desc;
        (void)out_device;
        return RHI_ERR_UNSUPPORTED;
#endif

    case RHI_BACKEND_VULKAN:
#if defined(RHI_ENABLE_VULKAN)
        return rhi_vulkan_create(desc, out_device);
#else
        (void)desc;
        (void)out_device;
        return RHI_ERR_UNSUPPORTED;
#endif

    case RHI_BACKEND_D3D12:
#if defined(RHI_ENABLE_D3D12)
        return rhi_d3d12_create(desc, out_device);
#else
        (void)desc;
        (void)out_device;
        return RHI_ERR_UNSUPPORTED;
#endif

    case RHI_BACKEND_METAL:
#if defined(RHI_ENABLE_METAL)
        return rhi_metal_create(desc, out_device);
#else
        (void)desc;
        (void)out_device;
        return RHI_ERR_UNSUPPORTED;
#endif

    case RHI_BACKEND_AUTO:
    default:
        return RHI_ERR_INVALID_ARG;
    }
}

/* =========================================================================
 * Device & Lifecycle
 * ========================================================================= */

RHI_Result rhi_create_device(const RHI_DeviceDesc *desc, RHI_Device **out_device) {
    if (desc == NULL || out_device == NULL) {
        return RHI_ERR_INVALID_ARG;
    }
    *out_device = NULL;

    if (desc->surface.type == RHI_SURFACE_NONE ||
        desc->surface.width == 0u ||
        desc->surface.height == 0u) {
        return RHI_ERR_INVALID_ARG;
    }

    RHI_Result res = RHI_ERR_UNSUPPORTED;

    if (desc->backend == RHI_BACKEND_AUTO) {
        /* Priority order for modern APIs with OpenGL as broad compatibility fallback */
        static const RHI_BackendType k_priority[] = {
            RHI_BACKEND_METAL,
            RHI_BACKEND_D3D12,
            RHI_BACKEND_VULKAN,
            RHI_BACKEND_OPENGL
        };
        const size_t count = sizeof(k_priority) / sizeof(k_priority[0]);
        for (size_t i = 0u; i < count; i++) {
            res = rhi_try_create_backend(k_priority[i], desc, out_device);
            if (res == RHI_OK && *out_device != NULL) {
                break;
            }
        }
    } else {
        res = rhi_try_create_backend(desc->backend, desc, out_device);
    }

    if (res != RHI_OK) {
        *out_device = NULL;
        if (desc->log_callback != NULL) {
            const char *msg = (desc->backend == RHI_BACKEND_AUTO)
                ? "rhi_create_device: no candidate backend could be initialized"
                : "rhi_create_device: failed to initialize requested backend";
            desc->log_callback(RHI_LOG_ERROR, msg, desc->log_user_data);
        }
        return res;
    }

    if (*out_device == NULL || (*out_device)->vtable == NULL) {
        if (desc->log_callback != NULL) {
            desc->log_callback(RHI_LOG_ERROR, "rhi_create_device: backend returned NULL device or NULL vtable", desc->log_user_data);
        }
        *out_device = NULL;
        return RHI_ERR_BACKEND_INIT_FAILED;
    }

    /* Backends should copy desc->log_callback / desc->log_user_data at creation time;
     * assign them here as well for consistency. */
    (*out_device)->log_callback = desc->log_callback;
    (*out_device)->log_user_data = desc->log_user_data;
    return RHI_OK;
}

void rhi_destroy_device(RHI_Device *device) {
    if (!rhi_has_vtable(device) || device->vtable->destroy == NULL) {
        return;
    }
    device->vtable->destroy(device);
}

const RHI_Capabilities *rhi_get_capabilities(const RHI_Device *device) {
    if (device == NULL) {
        return NULL;
    }
    return &device->caps;
}

RHI_Format rhi_get_swapchain_format(const RHI_Device *device) {
    if (device == NULL) {
        return RHI_FORMAT_UNDEFINED;
    }
    return device->caps.swapchain_color_format;
}

RHI_Result rhi_resize(RHI_Device *device, uint32_t width, uint32_t height) {
    if (!rhi_has_vtable(device)) {
        return RHI_ERR_INVALID_ARG;
    }
    if (width == 0u || height == 0u) {
        return RHI_STATUS_MINIMIZED;
    }
    if (device->vtable->resize == NULL) {
        return RHI_ERR_UNSUPPORTED;
    }
    return device->vtable->resize(device, width, height);
}

RHI_Result rhi_begin_frame(RHI_Device *device) {
    if (!rhi_has_vtable(device)) {
        return RHI_ERR_INVALID_ARG;
    }
    if (device->vtable->begin_frame == NULL) {
        return RHI_ERR_UNSUPPORTED;
    }
    return device->vtable->begin_frame(device);
}

RHI_Result rhi_end_frame(RHI_Device *device) {
    if (!rhi_has_vtable(device)) {
        return RHI_ERR_INVALID_ARG;
    }
    if (device->vtable->end_frame == NULL) {
        return RHI_ERR_UNSUPPORTED;
    }
    return device->vtable->end_frame(device);
}

RHI_Result rhi_present(RHI_Device *device) {
    if (!rhi_has_vtable(device)) {
        return RHI_ERR_INVALID_ARG;
    }
    if (device->vtable->present == NULL) {
        return RHI_ERR_UNSUPPORTED;
    }
    return device->vtable->present(device);
}

/* =========================================================================
 * Resource Creation & Updates
 * ========================================================================= */

RHI_Buffer rhi_create_buffer(RHI_Device *device, const RHI_BufferDesc *desc) {
    if (!rhi_has_vtable(device) || device->vtable->create_buffer == NULL ||
        desc == NULL || desc->size == 0u || desc->usage == 0u) {
        return RHI_INVALID_HANDLE(RHI_Buffer);
    }
    return device->vtable->create_buffer(device, desc);
}

void rhi_destroy_buffer(RHI_Device *device, RHI_Buffer buffer) {
    if (!rhi_has_vtable(device) || device->vtable->destroy_buffer == NULL ||
        !RHI_HANDLE_IS_VALID(buffer)) {
        return;
    }
    device->vtable->destroy_buffer(device, buffer);
}

RHI_Result rhi_update_buffer(RHI_Device *device, RHI_Buffer buffer, size_t offset, const void *data, size_t size) {
    if (!rhi_has_vtable(device) || !RHI_HANDLE_IS_VALID(buffer) ||
        data == NULL || size == 0u || offset > (SIZE_MAX - size)) {
        return RHI_ERR_INVALID_ARG;
    }
    if (device->vtable->update_buffer == NULL) {
        return RHI_ERR_UNSUPPORTED;
    }
    return device->vtable->update_buffer(device, buffer, offset, data, size);
}

RHI_Texture rhi_create_texture(RHI_Device *device, const RHI_TextureDesc *desc) {
    const uint32_t k_valid_usage_mask =
        RHI_TEXTURE_SAMPLED |
        RHI_TEXTURE_COLOR_TARGET |
        RHI_TEXTURE_DEPTH_TARGET |
        RHI_TEXTURE_STORAGE;

    if (!rhi_has_vtable(device) || device->vtable->create_texture == NULL ||
        desc == NULL || desc->format == RHI_FORMAT_UNDEFINED ||
        desc->width == 0u || desc->height == 0u ||
        desc->usage == 0u || (desc->usage & ~k_valid_usage_mask) != 0u ||
        !rhi_is_valid_sample_count(desc->sample_count)) {
        return RHI_INVALID_HANDLE(RHI_Texture);
    }

    if (desc->type == RHI_TEXTURE_CUBE &&
        desc->depth_or_layers != 0u && desc->depth_or_layers != 6u) {
        rhi_log(device, RHI_LOG_ERROR, "rhi_create_texture: cubemap depth_or_layers must be 0 or 6");
        return RHI_INVALID_HANDLE(RHI_Texture);
    }

    if (desc->depth_or_layers == 0u) {
        RHI_TextureDesc normalized = *desc;
        normalized.depth_or_layers = (desc->type == RHI_TEXTURE_CUBE) ? 6u : 1u;
        return device->vtable->create_texture(device, &normalized);
    }
    return device->vtable->create_texture(device, desc);
}

void rhi_destroy_texture(RHI_Device *device, RHI_Texture texture) {
    if (!rhi_has_vtable(device) || device->vtable->destroy_texture == NULL ||
        !RHI_HANDLE_IS_VALID(texture)) {
        return;
    }
    device->vtable->destroy_texture(device, texture);
}

RHI_Result rhi_update_texture(
    RHI_Device *device,
    RHI_Texture texture,
    const RHI_TextureRegion *region,
    const void *data,
    size_t row_pitch,
    size_t slice_pitch
) {
    if (!rhi_has_vtable(device) || !RHI_HANDLE_IS_VALID(texture) ||
        region == NULL || data == NULL ||
        region->width == 0u || region->height == 0u || region->depth == 0u) {
        return RHI_ERR_INVALID_ARG;
    }
    if (device->vtable->update_texture == NULL) {
        return RHI_ERR_UNSUPPORTED;
    }
    return device->vtable->update_texture(device, texture, region, data, row_pitch, slice_pitch);
}

RHI_Sampler rhi_create_sampler(RHI_Device *device, const RHI_SamplerDesc *desc) {
    if (!rhi_has_vtable(device) || device->vtable->create_sampler == NULL || desc == NULL) {
        return RHI_INVALID_HANDLE(RHI_Sampler);
    }
    return device->vtable->create_sampler(device, desc);
}

void rhi_destroy_sampler(RHI_Device *device, RHI_Sampler sampler) {
    if (!rhi_has_vtable(device) || device->vtable->destroy_sampler == NULL ||
        !RHI_HANDLE_IS_VALID(sampler)) {
        return;
    }
    device->vtable->destroy_sampler(device, sampler);
}

RHI_Shader rhi_create_shader(RHI_Device *device, const RHI_ShaderDesc *desc) {
    if (!rhi_has_vtable(device) || device->vtable->create_shader == NULL ||
        desc == NULL || desc->data == NULL || desc->size == 0u ||
        !rhi_is_valid_shader_stage(desc->stage)) {
        return RHI_INVALID_HANDLE(RHI_Shader);
    }
    return device->vtable->create_shader(device, desc);
}

void rhi_destroy_shader(RHI_Device *device, RHI_Shader shader) {
    if (!rhi_has_vtable(device) || device->vtable->destroy_shader == NULL ||
        !RHI_HANDLE_IS_VALID(shader)) {
        return;
    }
    device->vtable->destroy_shader(device, shader);
}

RHI_Pipeline rhi_create_pipeline(RHI_Device *device, const RHI_PipelineDesc *desc) {
    if (!rhi_has_vtable(device) || device->vtable->create_pipeline == NULL || desc == NULL) {
        return RHI_INVALID_HANDLE(RHI_Pipeline);
    }
    if (desc->bind_layout_count > RHI_MAX_BIND_GROUPS ||
        desc->attribute_count > RHI_MAX_VERTEX_ATTRIBUTES ||
        desc->vertex_buffer_count > RHI_MAX_VERTEX_BUFFERS ||
        desc->color_format_count > RHI_MAX_COLOR_ATTACHMENTS ||
        !rhi_is_valid_sample_count(desc->sample_count)) {
        rhi_log(device, RHI_LOG_ERROR, "rhi_create_pipeline: descriptor value out of range");
        return RHI_INVALID_HANDLE(RHI_Pipeline);
    }
    for (uint32_t i = 0u; i < desc->bind_layout_count; i++) {
        if (desc->bind_layouts[i].entry_count > RHI_MAX_BIND_SLOTS) {
            rhi_log(device, RHI_LOG_ERROR, "rhi_create_pipeline: bind layout entry_count exceeds RHI_MAX_BIND_SLOTS");
            return RHI_INVALID_HANDLE(RHI_Pipeline);
        }
    }
    if (desc->push_constant_size > 0u &&
        device->caps.max_push_constant_size > 0u &&
        desc->push_constant_size > device->caps.max_push_constant_size) {
        rhi_log(device, RHI_LOG_ERROR, "rhi_create_pipeline: push_constant_size exceeds device limit");
        return RHI_INVALID_HANDLE(RHI_Pipeline);
    }
    const bool is_compute = RHI_HANDLE_IS_VALID(desc->compute_shader);
    if (is_compute && (RHI_HANDLE_IS_VALID(desc->vertex_shader) || RHI_HANDLE_IS_VALID(desc->fragment_shader))) {
        rhi_log(device, RHI_LOG_ERROR, "rhi_create_pipeline: cannot mix compute shader with graphics shaders");
        return RHI_INVALID_HANDLE(RHI_Pipeline);
    }
    if (!is_compute && (!RHI_HANDLE_IS_VALID(desc->vertex_shader) || !RHI_HANDLE_IS_VALID(desc->fragment_shader))) {
        rhi_log(device, RHI_LOG_ERROR, "rhi_create_pipeline: graphics pipeline requires valid vertex and fragment shaders");
        return RHI_INVALID_HANDLE(RHI_Pipeline);
    }
    return device->vtable->create_pipeline(device, desc);
}

void rhi_destroy_pipeline(RHI_Device *device, RHI_Pipeline pipeline) {
    if (!rhi_has_vtable(device) || device->vtable->destroy_pipeline == NULL ||
        !RHI_HANDLE_IS_VALID(pipeline)) {
        return;
    }
    device->vtable->destroy_pipeline(device, pipeline);
}

RHI_RenderTarget rhi_create_render_target(RHI_Device *device, const RHI_RenderTargetDesc *desc) {
    if (!rhi_has_vtable(device) || device->vtable->create_render_target == NULL ||
        desc == NULL || desc->width == 0u || desc->height == 0u ||
        desc->color_count > RHI_MAX_COLOR_ATTACHMENTS) {
        return RHI_INVALID_HANDLE(RHI_RenderTarget);
    }
    return device->vtable->create_render_target(device, desc);
}

void rhi_destroy_render_target(RHI_Device *device, RHI_RenderTarget target) {
    if (!rhi_has_vtable(device) || device->vtable->destroy_render_target == NULL ||
        !RHI_HANDLE_IS_VALID(target)) {
        return;
    }
    device->vtable->destroy_render_target(device, target);
}

RHI_BindGroup rhi_create_bind_group(RHI_Device *device, const RHI_BindGroupDesc *desc) {
    if (!rhi_has_vtable(device) || device->vtable->create_bind_group == NULL ||
        desc == NULL || desc->entry_count > RHI_MAX_BIND_SLOTS) {
        return RHI_INVALID_HANDLE(RHI_BindGroup);
    }
    if (desc->layout != NULL && desc->layout->entry_count > RHI_MAX_BIND_SLOTS) {
        return RHI_INVALID_HANDLE(RHI_BindGroup);
    }
    return device->vtable->create_bind_group(device, desc);
}

void rhi_destroy_bind_group(RHI_Device *device, RHI_BindGroup group) {
    if (!rhi_has_vtable(device) || device->vtable->destroy_bind_group == NULL ||
        !RHI_HANDLE_IS_VALID(group)) {
        return;
    }
    device->vtable->destroy_bind_group(device, group);
}

/* =========================================================================
 * Render Pass, Drawing, Compute & Synchronization
 * ========================================================================= */

void rhi_begin_pass(RHI_Device *device, const RHI_PassDesc *desc) {
    if (!rhi_has_vtable(device) || device->vtable->begin_pass == NULL ||
        desc == NULL || desc->color_count > RHI_MAX_COLOR_ATTACHMENTS) {
        rhi_log_debug_warn(device, "rhi_begin_pass: invalid arguments or missing backend callback");
        return;
    }
    device->vtable->begin_pass(device, desc);
}

void rhi_end_pass(RHI_Device *device) {
    if (!rhi_has_vtable(device) || device->vtable->end_pass == NULL) {
        rhi_log_debug_warn(device, "rhi_end_pass: invalid device or missing backend callback");
        return;
    }
    device->vtable->end_pass(device);
}

void rhi_set_pipeline(RHI_Device *device, RHI_Pipeline pipeline) {
    if (!rhi_has_vtable(device) || device->vtable->set_pipeline == NULL ||
        !RHI_HANDLE_IS_VALID(pipeline)) {
        rhi_log_debug_warn(device, "rhi_set_pipeline: invalid arguments or missing backend callback");
        return;
    }
    device->vtable->set_pipeline(device, pipeline);
}

void rhi_set_bind_group(
    RHI_Device *device,
    uint32_t set_index,
    RHI_BindGroup group,
    uint32_t dynamic_offset_count,
    const uint32_t *dynamic_offsets
) {
    if (!rhi_has_vtable(device) || device->vtable->set_bind_group == NULL ||
        set_index >= RHI_MAX_BIND_GROUPS || !RHI_HANDLE_IS_VALID(group) ||
        dynamic_offset_count > RHI_MAX_DYNAMIC_OFFSETS ||
        (dynamic_offset_count > 0u && dynamic_offsets == NULL)) {
        rhi_log_debug_warn(device, "rhi_set_bind_group: invalid arguments or missing backend callback");
        return;
    }
    device->vtable->set_bind_group(device, set_index, group, dynamic_offset_count, dynamic_offsets);
}

void rhi_push_constants(RHI_Device *device, uint32_t stages, uint32_t offset, uint32_t size, const void *data) {
    if (!rhi_has_vtable(device) || device->vtable->push_constants == NULL ||
        stages == 0u || size == 0u || data == NULL || offset > (UINT32_MAX - size)) {
        rhi_log_debug_warn(device, "rhi_push_constants: invalid arguments or missing backend callback");
        return;
    }
    if (device->caps.max_push_constant_size > 0u &&
        (offset + size) > device->caps.max_push_constant_size) {
        rhi_log_debug_warn(device, "rhi_push_constants: range exceeds max_push_constant_size");
        return;
    }
    device->vtable->push_constants(device, stages, offset, size, data);
}

void rhi_set_vertex_buffer(RHI_Device *device, uint32_t slot, RHI_Buffer buffer, size_t offset) {
    if (!rhi_has_vtable(device) || device->vtable->set_vertex_buffer == NULL ||
        slot >= RHI_MAX_VERTEX_BUFFERS || !RHI_HANDLE_IS_VALID(buffer)) {
        rhi_log_debug_warn(device, "rhi_set_vertex_buffer: invalid arguments or missing backend callback");
        return;
    }
    device->vtable->set_vertex_buffer(device, slot, buffer, offset);
}

void rhi_set_index_buffer(RHI_Device *device, RHI_Buffer buffer, RHI_IndexType type, size_t offset) {
    if (!rhi_has_vtable(device) || device->vtable->set_index_buffer == NULL ||
        !RHI_HANDLE_IS_VALID(buffer)) {
        rhi_log_debug_warn(device, "rhi_set_index_buffer: invalid arguments or missing backend callback");
        return;
    }
    device->vtable->set_index_buffer(device, buffer, type, offset);
}

void rhi_set_viewport(RHI_Device *device, const RHI_Viewport *viewport) {
    if (!rhi_has_vtable(device) || device->vtable->set_viewport == NULL || viewport == NULL) {
        rhi_log_debug_warn(device, "rhi_set_viewport: invalid arguments or missing backend callback");
        return;
    }
    device->vtable->set_viewport(device, viewport);
}

void rhi_set_scissor(RHI_Device *device, const RHI_Rect *scissor) {
    if (!rhi_has_vtable(device) || device->vtable->set_scissor == NULL || scissor == NULL) {
        rhi_log_debug_warn(device, "rhi_set_scissor: invalid arguments or missing backend callback");
        return;
    }
    device->vtable->set_scissor(device, scissor);
}

void rhi_draw(RHI_Device *device, uint32_t vertex_count, uint32_t instance_count, uint32_t first_vertex, uint32_t first_instance) {
    if (!rhi_has_vtable(device) || device->vtable->draw == NULL ||
        vertex_count == 0u || instance_count == 0u) {
        return;
    }
    device->vtable->draw(device, vertex_count, instance_count, first_vertex, first_instance);
}

void rhi_draw_indirect(RHI_Device *device, RHI_Buffer indirect_buffer, size_t offset, uint32_t draw_count, uint32_t stride) {
    if (!rhi_has_vtable(device) || device->vtable->draw_indirect == NULL ||
        !RHI_HANDLE_IS_VALID(indirect_buffer) || draw_count == 0u) {
        rhi_log_debug_warn(device, "rhi_draw_indirect: invalid arguments or missing backend callback");
        return;
    }
    if (stride == 0u) {
        stride = RHI_INDIRECT_DRAW_STRIDE;
    }
    /* Allow stride < RHI_INDIRECT_DRAW_STRIDE only when draw_count == 1 (single draw command). */
    if (draw_count > 1u && stride < RHI_INDIRECT_DRAW_STRIDE) {
        rhi_log_debug_warn(device, "rhi_draw_indirect: stride smaller than RHI_INDIRECT_DRAW_STRIDE for multi-draw");
        return;
    }
    device->vtable->draw_indirect(device, indirect_buffer, offset, draw_count, stride);
}

void rhi_draw_indexed(RHI_Device *device, uint32_t index_count, uint32_t instance_count, uint32_t first_index, int32_t vertex_offset, uint32_t first_instance) {
    if (!rhi_has_vtable(device) || device->vtable->draw_indexed == NULL ||
        index_count == 0u || instance_count == 0u) {
        return;
    }
    device->vtable->draw_indexed(device, index_count, instance_count, first_index, vertex_offset, first_instance);
}

void rhi_draw_indexed_indirect(RHI_Device *device, RHI_Buffer indirect_buffer, size_t offset, uint32_t draw_count, uint32_t stride) {
    if (!rhi_has_vtable(device) || device->vtable->draw_indexed_indirect == NULL ||
        !RHI_HANDLE_IS_VALID(indirect_buffer) || draw_count == 0u) {
        rhi_log_debug_warn(device, "rhi_draw_indexed_indirect: invalid arguments or missing backend callback");
        return;
    }
    if (stride == 0u) {
        stride = RHI_INDIRECT_INDEXED_STRIDE;
    }
    /* Allow stride < RHI_INDIRECT_INDEXED_STRIDE only when draw_count == 1 (single draw command). */
    if (draw_count > 1u && stride < RHI_INDIRECT_INDEXED_STRIDE) {
        rhi_log_debug_warn(device, "rhi_draw_indexed_indirect: stride smaller than RHI_INDIRECT_INDEXED_STRIDE for multi-draw");
        return;
    }
    device->vtable->draw_indexed_indirect(device, indirect_buffer, offset, draw_count, stride);
}

void rhi_dispatch_compute(RHI_Device *device, uint32_t group_x, uint32_t group_y, uint32_t group_z) {
    if (!rhi_has_vtable(device) || device->vtable->dispatch_compute == NULL ||
        group_x == 0u || group_y == 0u || group_z == 0u) {
        rhi_log_debug_warn(device, "rhi_dispatch_compute: invalid group counts or missing backend callback");
        return;
    }
    device->vtable->dispatch_compute(device, group_x, group_y, group_z);
}

void rhi_memory_barrier(RHI_Device *device, uint32_t barrier_flags) {
    if (!rhi_has_vtable(device) || device->vtable->memory_barrier == NULL ||
        barrier_flags == 0u) {
        rhi_log_debug_warn(device, "rhi_memory_barrier: invalid flags or missing backend callback");
        return;
    }
    device->vtable->memory_barrier(device, barrier_flags);
}

void rhi_resource_barrier(
    RHI_Device *device,
    uint32_t texture_barrier_count,
    const RHI_TextureBarrier *texture_barriers,
    uint32_t buffer_barrier_count,
    const RHI_BufferBarrier *buffer_barriers
) {
    if (!rhi_has_vtable(device) || device->vtable->resource_barrier == NULL) {
        rhi_log_debug_warn(device, "rhi_resource_barrier: invalid device or missing backend callback");
        return;
    }
    if ((texture_barrier_count > 0u && texture_barriers == NULL) ||
        (buffer_barrier_count > 0u && buffer_barriers == NULL) ||
        (texture_barrier_count == 0u && buffer_barrier_count == 0u)) {
        rhi_log_debug_warn(device, "rhi_resource_barrier: empty or NULL barrier arrays");
        return;
    }
    device->vtable->resource_barrier(device, texture_barrier_count, texture_barriers, buffer_barrier_count, buffer_barriers);
}

void rhi_transition_textures(RHI_Device *device, uint32_t count, const RHI_TextureBarrier *barriers) {
    rhi_resource_barrier(device, count, barriers, 0u, NULL);
}

void rhi_transition_buffers(RHI_Device *device, uint32_t count, const RHI_BufferBarrier *barriers) {
    rhi_resource_barrier(device, 0u, NULL, count, barriers);
}