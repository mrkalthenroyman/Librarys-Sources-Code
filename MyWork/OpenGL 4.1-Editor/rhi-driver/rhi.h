/*
 * rhi.h - Unified Rendering Hardware Interface (C11)
 *
 * Cross-platform abstraction layer for:
 *   - OpenGL 4.6 Core (Windows / Linux) & OpenGL ES 3.2 (Android / HarmonyOS)
 *   - Vulkan (Windows / Linux / Android / HarmonyOS)
 *   - DirectX 12 (Windows)
 *   - Metal (macOS / iOS / iPadOS)
 *
 * Zero external dependencies: only <stdint.h>, <stddef.h>, <stdbool.h>.
 */

#ifndef ENGINE_RHI_H_
#define ENGINE_RHI_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Constants & Limits
 * ========================================================================= */

#define RHI_INVALID_HANDLE_ID       0u
#define RHI_MAX_VERTEX_ATTRIBUTES   16u
#define RHI_MAX_VERTEX_BUFFERS      8u
#define RHI_MAX_COLOR_ATTACHMENTS   8u
#define RHI_MAX_BIND_SLOTS          32u
#define RHI_MAX_BIND_GROUPS         4u
#define RHI_MAX_DYNAMIC_OFFSETS     16u
#define RHI_MAX_PUSH_CONSTANT_SIZE  128u
#define RHI_INDIRECT_DRAW_STRIDE    16u /* 4 x uint32_t */
#define RHI_INDIRECT_INDEXED_STRIDE 20u /* 5 x uint32_t */

/* =========================================================================
 * Result & Logging
 * ========================================================================= */

typedef enum RHI_Result {
    RHI_OK = 0,
    RHI_STATUS_SUBOPTIMAL,          /* Swapchain still usable, recreate soon */
    RHI_STATUS_MINIMIZED,           /* Surface has zero area / minimized; skip draw */
    RHI_ERR_SWAPCHAIN_OUT_OF_DATE,    /* Recreate swapchain via rhi_resize before drawing */
    RHI_ERR_INVALID_ARG,
    RHI_ERR_OUT_OF_MEMORY,
    RHI_ERR_UNSUPPORTED,
    RHI_ERR_BACKEND_INIT_FAILED,
    RHI_ERR_SHADER_COMPILE_FAILED,
    RHI_ERR_PIPELINE_CREATE_FAILED,
    RHI_ERR_DEVICE_LOST
} RHI_Result;

typedef enum RHI_LogLevel {
    RHI_LOG_INFO = 0,
    RHI_LOG_WARNING,
    RHI_LOG_ERROR
} RHI_LogLevel;

typedef void (*RHI_LogCallback)(RHI_LogLevel level, const char *message, void *user_data);

/* =========================================================================
 * Backend & Device Handles
 * ========================================================================= */

typedef enum RHI_BackendType {
    RHI_BACKEND_AUTO = 0,
    RHI_BACKEND_OPENGL,
    RHI_BACKEND_VULKAN,
    RHI_BACKEND_D3D12,
    RHI_BACKEND_METAL
} RHI_BackendType;

typedef struct RHI_Device RHI_Device;

typedef struct RHI_Buffer       { uint32_t id; uint32_t generation; } RHI_Buffer;
typedef struct RHI_Texture      { uint32_t id; uint32_t generation; } RHI_Texture;
typedef struct RHI_Sampler      { uint32_t id; uint32_t generation; } RHI_Sampler;
typedef struct RHI_Shader       { uint32_t id; uint32_t generation; } RHI_Shader;
typedef struct RHI_Pipeline     { uint32_t id; uint32_t generation; } RHI_Pipeline;
typedef struct RHI_RenderTarget { uint32_t id; uint32_t generation; } RHI_RenderTarget;
typedef struct RHI_BindGroup    { uint32_t id; uint32_t generation; } RHI_BindGroup;

/* Handle validity & equality helpers (safe in both C11 and C++17) */
#define RHI_HANDLE_IS_VALID(h)  ((h).id != RHI_INVALID_HANDLE_ID)
#define RHI_HANDLE_EQUAL(a, b)  (((a).id == (b).id) && ((a).generation == (b).generation))

#ifdef __cplusplus
  #define RHI_INVALID_HANDLE(Type) Type{ 0u, 0u }
#else
  #define RHI_INVALID_HANDLE(Type) ((Type){ 0u, 0u })
#endif

/* =========================================================================
 * Formats & Resource Enums
 * ========================================================================= */

typedef enum RHI_Format {
    RHI_FORMAT_UNDEFINED = 0,

    /* Uncompressed Color */
    RHI_FORMAT_R8_UNORM,
    RHI_FORMAT_RG8_UNORM,
    RHI_FORMAT_RGBA8_UNORM,
    RHI_FORMAT_RGBA8_SRGB,
    RHI_FORMAT_BGRA8_UNORM,
    RHI_FORMAT_BGRA8_SRGB,
    RHI_FORMAT_R16_FLOAT,
    RHI_FORMAT_RG16_FLOAT,
    RHI_FORMAT_RGBA16_FLOAT,
    RHI_FORMAT_R32_FLOAT,
    RHI_FORMAT_RG32_FLOAT,
    RHI_FORMAT_RGB32_FLOAT,
    RHI_FORMAT_RGBA32_FLOAT,

    /* Depth / Stencil */
    RHI_FORMAT_D24_UNORM_S8_UINT,
    RHI_FORMAT_D32_FLOAT,
    RHI_FORMAT_D32_FLOAT_S8_UINT,

    /* Desktop Compressed (BC / S3TC / RGTC / BPTC) */
    RHI_FORMAT_BC1_RGBA_UNORM,
    RHI_FORMAT_BC1_RGBA_SRGB,
    RHI_FORMAT_BC3_RGBA_UNORM,
    RHI_FORMAT_BC3_RGBA_SRGB,
    RHI_FORMAT_BC5_RG_UNORM,
    RHI_FORMAT_BC7_RGBA_UNORM,
    RHI_FORMAT_BC7_RGBA_SRGB,

    /* Mobile Compressed (ETC2 / ASTC) */
    RHI_FORMAT_ETC2_RGBA8_UNORM,
    RHI_FORMAT_ETC2_RGBA8_SRGB,
    RHI_FORMAT_ASTC_4X4_RGBA_UNORM,
    RHI_FORMAT_ASTC_4X4_RGBA_SRGB
} RHI_Format;

/* =========================================================================
 * Surface & Capabilities
 * ========================================================================= */

typedef enum RHI_SurfaceType {
    RHI_SURFACE_NONE = 0,
    RHI_SURFACE_WINDOWS_HWND,          /* window_handle: HWND */
    RHI_SURFACE_LINUX_XLIB,            /* window_handle: Window (cast), display_handle: Display* */
    RHI_SURFACE_LINUX_WAYLAND,         /* window_handle: wl_surface*, display_handle: wl_display* */
    RHI_SURFACE_ANDROID_NATIVE_WINDOW, /* window_handle: ANativeWindow* */
    RHI_SURFACE_HARMONY_NATIVE_WINDOW, /* window_handle: OHNativeWindow* */
    RHI_SURFACE_APPLE_METAL_LAYER,     /* window_handle: CAMetalLayer* */
    RHI_SURFACE_APPLE_NS_VIEW,         /* window_handle: NSView* */
    RHI_SURFACE_APPLE_UI_VIEW          /* window_handle: UIView* */
} RHI_SurfaceType;

typedef struct RHI_SurfaceDesc {
    RHI_SurfaceType type;
    void *window_handle;
    /* Optional display/connection handle (e.g., Display* on X11, wl_display* on Wayland). */
    void *display_handle;
    uint32_t width;
    uint32_t height;
    bool vsync;
} RHI_SurfaceDesc;

typedef struct RHI_DeviceDesc {
    RHI_BackendType backend;
    RHI_SurfaceDesc surface;
    bool enable_debug;
    const char *app_name;
    RHI_LogCallback log_callback;
    void *log_user_data;
} RHI_DeviceDesc;

/* Bitmask values for supported shader languages */
typedef enum RHI_ShaderLanguage {
    RHI_SHADER_LANG_GLSL  = 1u << 0,
    RHI_SHADER_LANG_SPIRV = 1u << 1,
    RHI_SHADER_LANG_HLSL  = 1u << 2,
    RHI_SHADER_LANG_MSL   = 1u << 3
} RHI_ShaderLanguage;

typedef struct RHI_Capabilities {
    RHI_BackendType active_backend;
    uint32_t api_major;
    uint32_t api_minor;
    uint32_t supported_shader_langs;             /* Bitmask of RHI_ShaderLanguage */
    RHI_Format swapchain_color_format;
    RHI_Format swapchain_depth_format;
    uint32_t max_texture_size;
    uint32_t max_color_attachments;
    uint32_t max_sample_count;
    uint32_t max_uniform_buffer_size;
    uint32_t max_push_constant_size;
    uint32_t min_uniform_buffer_offset_alignment; /* Required alignment for dynamic UBO offsets */
    uint32_t min_storage_buffer_offset_alignment; /* Required alignment for dynamic SSBO offsets */
    float max_anisotropy;                        /* Matches RHI_SamplerDesc.max_anisotropy */
    bool compute_shaders;
    bool storage_buffers;
    bool multi_draw_indirect;
    bool multi_draw_indirect_count;
    bool direct_state_access;
    bool persistent_mapped_buffers;
    bool anisotropic_filtering;
    bool debug_output;
    bool ray_tracing;
    bool mesh_shaders;
    char renderer_name[128];
} RHI_Capabilities;

/* =========================================================================
 * Pipeline & Resource Enums
 * ========================================================================= */

typedef enum RHI_VertexFormat {
    RHI_VERTEX_FLOAT = 0,
    RHI_VERTEX_FLOAT2,
    RHI_VERTEX_FLOAT3,
    RHI_VERTEX_FLOAT4,
    RHI_VERTEX_INT,
    RHI_VERTEX_INT2,
    RHI_VERTEX_INT3,
    RHI_VERTEX_INT4,
    RHI_VERTEX_UINT,
    RHI_VERTEX_SHORT2_NORM,
    RHI_VERTEX_USHORT2_NORM,
    RHI_VERTEX_UBYTE4_NORM
} RHI_VertexFormat;

typedef enum RHI_IndexType {
    RHI_INDEX_UINT16 = 0,
    RHI_INDEX_UINT32
} RHI_IndexType;

typedef enum RHI_BufferUsage {
    RHI_BUFFER_VERTEX   = 1u << 0,
    RHI_BUFFER_INDEX    = 1u << 1,
    RHI_BUFFER_UNIFORM  = 1u << 2,
    RHI_BUFFER_STORAGE  = 1u << 3,
    RHI_BUFFER_INDIRECT = 1u << 4
} RHI_BufferUsage;

typedef enum RHI_BufferMemory {
    RHI_MEMORY_STATIC = 0,
    RHI_MEMORY_DYNAMIC,
    RHI_MEMORY_STREAM
} RHI_BufferMemory;

typedef enum RHI_TextureType {
    RHI_TEXTURE_2D = 0,
    RHI_TEXTURE_3D,
    RHI_TEXTURE_CUBE,
    RHI_TEXTURE_2D_ARRAY
} RHI_TextureType;

typedef enum RHI_TextureUsage {
    RHI_TEXTURE_SAMPLED      = 1u << 0,
    RHI_TEXTURE_COLOR_TARGET = 1u << 1,
    RHI_TEXTURE_DEPTH_TARGET = 1u << 2,
    RHI_TEXTURE_STORAGE      = 1u << 3
} RHI_TextureUsage;

typedef enum RHI_Filter {
    RHI_FILTER_NEAREST = 0,
    RHI_FILTER_LINEAR
} RHI_Filter;

typedef enum RHI_AddressMode {
    RHI_ADDRESS_REPEAT = 0,
    RHI_ADDRESS_CLAMP_TO_EDGE,
    RHI_ADDRESS_MIRRORED_REPEAT
} RHI_AddressMode;

/* Bitmask-friendly shader stages for single-stage selection and layout visibility */
typedef enum RHI_ShaderStage {
    RHI_SHADER_VERTEX   = 1u << 0,
    RHI_SHADER_FRAGMENT = 1u << 1,
    RHI_SHADER_COMPUTE  = 1u << 2,
    RHI_SHADER_ALL      = (1u << 0) | (1u << 1) | (1u << 2)
} RHI_ShaderStage;

typedef enum RHI_PrimitiveTopology {
    RHI_TOPOLOGY_TRIANGLES = 0,
    RHI_TOPOLOGY_TRIANGLE_STRIP,
    RHI_TOPOLOGY_LINES,
    RHI_TOPOLOGY_POINTS
} RHI_PrimitiveTopology;

typedef enum RHI_CullMode {
    RHI_CULL_NONE = 0,
    RHI_CULL_BACK,
    RHI_CULL_FRONT
} RHI_CullMode;

typedef enum RHI_FrontFace {
    RHI_FRONT_CCW = 0,
    RHI_FRONT_CW
} RHI_FrontFace;

typedef enum RHI_CompareOp {
    RHI_COMPARE_ALWAYS = 0,
    RHI_COMPARE_LESS,
    RHI_COMPARE_LESS_EQUAL,
    RHI_COMPARE_GREATER,
    RHI_COMPARE_GREATER_EQUAL,
    RHI_COMPARE_EQUAL,
    RHI_COMPARE_NOT_EQUAL,
    RHI_COMPARE_NEVER
} RHI_CompareOp;

typedef enum RHI_StencilOp {
    RHI_STENCIL_KEEP = 0,
    RHI_STENCIL_ZERO,
    RHI_STENCIL_REPLACE,
    RHI_STENCIL_INCR_CLAMP,
    RHI_STENCIL_DECR_CLAMP,
    RHI_STENCIL_INVERT,
    RHI_STENCIL_INCR_WRAP,
    RHI_STENCIL_DECR_WRAP
} RHI_StencilOp;

typedef enum RHI_BlendFactor {
    RHI_BLEND_ZERO = 0,
    RHI_BLEND_ONE,
    RHI_BLEND_SRC_ALPHA,
    RHI_BLEND_ONE_MINUS_SRC_ALPHA,
    RHI_BLEND_DST_ALPHA,
    RHI_BLEND_ONE_MINUS_DST_ALPHA
} RHI_BlendFactor;

typedef enum RHI_BlendOp {
    RHI_BLEND_OP_ADD = 0,
    RHI_BLEND_OP_SUBTRACT,
    RHI_BLEND_OP_REVERSE_SUBTRACT,
    RHI_BLEND_OP_MIN,
    RHI_BLEND_OP_MAX
} RHI_BlendOp;

typedef enum RHI_ColorWriteMask {
    RHI_COLOR_WRITE_DEFAULT = 0u, /* Zero-init defaults to writing all RGBA channels */
    RHI_COLOR_WRITE_R       = 1u << 0,
    RHI_COLOR_WRITE_G       = 1u << 1,
    RHI_COLOR_WRITE_B       = 1u << 2,
    RHI_COLOR_WRITE_A       = 1u << 3,
    RHI_COLOR_WRITE_ALL     = 0x0Fu,
    RHI_COLOR_WRITE_NONE    = 1u << 4  /* Explicitly disables all color channel writes */
} RHI_ColorWriteMask;

typedef enum RHI_LoadAction {
    RHI_LOAD_DONT_CARE = 0,
    RHI_LOAD_LOAD,
    RHI_LOAD_CLEAR
} RHI_LoadAction;

typedef enum RHI_StoreAction {
    RHI_STORE_DONT_CARE = 0,
    RHI_STORE_STORE
} RHI_StoreAction;

typedef enum RHI_ResourceType {
    RHI_RESOURCE_UNIFORM_BUFFER = 0,
    RHI_RESOURCE_STORAGE_BUFFER,
    RHI_RESOURCE_TEXTURE,
    RHI_RESOURCE_SAMPLER
} RHI_ResourceType;

typedef enum RHI_BarrierFlag {
    RHI_BARRIER_VERTEX_BUFFER  = 1u << 0,
    RHI_BARRIER_INDEX_BUFFER   = 1u << 1,
    RHI_BARRIER_UNIFORM_BUFFER = 1u << 2,
    RHI_BARRIER_STORAGE_BUFFER = 1u << 3,
    RHI_BARRIER_INDIRECT_CMD   = 1u << 4,
    RHI_BARRIER_TEXTURE_FETCH  = 1u << 5,
    RHI_BARRIER_IMAGE_ACCESS   = 1u << 6,
    RHI_BARRIER_FRAMEBUFFER    = 1u << 7,
    RHI_BARRIER_ALL            = 0xFFu
} RHI_BarrierFlag;

typedef enum RHI_ResourceState {
    RHI_STATE_UNDEFINED = 0,
    RHI_STATE_VERTEX_BUFFER,
    RHI_STATE_INDEX_BUFFER,
    RHI_STATE_UNIFORM_BUFFER,
    RHI_STATE_STORAGE_READ,
    RHI_STATE_STORAGE_WRITE,
    RHI_STATE_INDIRECT_ARG,
    RHI_STATE_SHADER_RESOURCE,
    RHI_STATE_COLOR_TARGET,
    RHI_STATE_DEPTH_TARGET,
    RHI_STATE_COPY_SRC,
    RHI_STATE_COPY_DST,
    RHI_STATE_PRESENT
} RHI_ResourceState;

/* =========================================================================
 * Resource Descriptors
 * ========================================================================= */

typedef struct RHI_BufferDesc {
    size_t size;
    uint32_t usage;           /* Bitmask of RHI_BufferUsage */
    RHI_BufferMemory memory;
    const void *initial_data; /* Optional */
    const char *label;        /* Optional debug name */
} RHI_BufferDesc;

typedef struct RHI_TextureDesc {
    RHI_TextureType type;
    RHI_Format format;
    uint32_t width;
    uint32_t height;
    uint32_t depth_or_layers;
    uint32_t mip_levels;
    uint32_t sample_count;    /* 0 or 1 = non-MSAA; 2/4/8/16 for MSAA */
    uint32_t usage;           /* Bitmask of RHI_TextureUsage */
    const void *initial_data; /* Optional */
    const char *label;        /* Optional debug name */
} RHI_TextureDesc;

typedef struct RHI_TextureRegion {
    uint32_t mip_level;
    uint32_t array_layer;
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t width;
    uint32_t height;
    uint32_t depth;
} RHI_TextureRegion;

typedef struct RHI_SamplerDesc {
    RHI_Filter min_filter;
    RHI_Filter mag_filter;
    RHI_Filter mip_filter;
    RHI_AddressMode address_u;
    RHI_AddressMode address_v;
    RHI_AddressMode address_w;
    float max_anisotropy;
    bool compare_enable;          /* Useful for shadow maps */
    RHI_CompareOp compare_op;
} RHI_SamplerDesc;

typedef struct RHI_ShaderDesc {
    RHI_ShaderStage stage;    /* Exactly one of VERTEX / FRAGMENT / COMPUTE */
    RHI_ShaderLanguage language;
    const void *data;
    size_t size;
    const char *entry_point;  /* Default "main" if NULL */
    const char *label;        /* Optional debug name */
} RHI_ShaderDesc;

typedef struct RHI_VertexAttribute {
    uint32_t location;
    uint32_t buffer_slot;
    uint32_t offset;
    RHI_VertexFormat format;
} RHI_VertexAttribute;

typedef struct RHI_VertexBufferLayout {
    uint32_t stride;
    bool per_instance;
} RHI_VertexBufferLayout;

typedef struct RHI_BindLayoutEntry {
    uint32_t slot;
    RHI_ResourceType type;
    uint32_t visibility;      /* Bitmask of RHI_ShaderStage */
    bool dynamic_offset;      /* True for dynamic UBO/SSBO offsets */
} RHI_BindLayoutEntry;

typedef struct RHI_BindLayoutDesc {
    uint32_t entry_count;
    RHI_BindLayoutEntry entries[RHI_MAX_BIND_SLOTS];
} RHI_BindLayoutDesc;

typedef struct RHI_StencilFaceState {
    RHI_StencilOp fail_op;
    RHI_StencilOp depth_fail_op;
    RHI_StencilOp pass_op;
    RHI_CompareOp compare_op;
} RHI_StencilFaceState;

typedef struct RHI_PipelineDesc {
    RHI_Shader vertex_shader;
    RHI_Shader fragment_shader;
    RHI_Shader compute_shader;              /* If valid, creates a compute pipeline */
    uint32_t compute_group_size[3];         /* Required by Metal compute pipelines (0 = backend default) */
    uint32_t push_constant_size;            /* In bytes; 0 = disabled */
    uint32_t bind_layout_count;
    RHI_BindLayoutDesc bind_layouts[RHI_MAX_BIND_GROUPS];
    uint32_t attribute_count;
    RHI_VertexAttribute attributes[RHI_MAX_VERTEX_ATTRIBUTES];
    uint32_t vertex_buffer_count;
    RHI_VertexBufferLayout vertex_buffers[RHI_MAX_VERTEX_BUFFERS];
    RHI_PrimitiveTopology topology;
    RHI_CullMode cull_mode;
    RHI_FrontFace front_face;
    uint32_t sample_count;                  /* 0 or 1 = non-MSAA; 2/4/8/16 for MSAA */
    bool depth_test;
    bool depth_write;
    RHI_CompareOp depth_compare;
    bool stencil_test;
    uint8_t stencil_read_mask;
    uint8_t stencil_write_mask;
    uint8_t stencil_reference;
    RHI_StencilFaceState stencil_front;
    RHI_StencilFaceState stencil_back;
    bool blend_enable;
    RHI_BlendFactor src_color;
    RHI_BlendFactor dst_color;
    RHI_BlendOp color_blend_op;
    RHI_BlendFactor src_alpha;
    RHI_BlendFactor dst_alpha;
    RHI_BlendOp alpha_blend_op;
    uint32_t color_write_mask;              /* 0 (RHI_COLOR_WRITE_DEFAULT) = RGBA; use RHI_COLOR_WRITE_NONE to disable */
    uint32_t color_format_count;
    RHI_Format color_formats[RHI_MAX_COLOR_ATTACHMENTS];
    RHI_Format depth_format;
    const char *label;                      /* Optional debug name */
} RHI_PipelineDesc;

typedef struct RHI_RenderTargetDesc {
    uint32_t width;
    uint32_t height;
    uint32_t color_count;
    RHI_Texture color_textures[RHI_MAX_COLOR_ATTACHMENTS];
    RHI_Texture depth_texture;              /* Optional */
    const char *label;                      /* Optional debug name */
} RHI_RenderTargetDesc;

typedef struct RHI_BindEntry {
    uint32_t slot;
    RHI_ResourceType type;
    RHI_Buffer buffer;
    size_t buffer_offset;
    size_t buffer_range;                    /* 0 = entire buffer */
    RHI_Texture texture;
    RHI_Sampler sampler;
} RHI_BindEntry;

typedef struct RHI_BindGroupDesc {
    /* Optional on OpenGL; used by Vulkan / D3D12 / Metal.
     * Implementation MUST deep-copy *layout by value if non-NULL (caller may pass stack pointer). */
    const RHI_BindLayoutDesc *layout;
    uint32_t entry_count;
    RHI_BindEntry entries[RHI_MAX_BIND_SLOTS];
    const char *label;                      /* Optional debug name */
} RHI_BindGroupDesc;

typedef struct RHI_TextureBarrier {
    RHI_Texture texture;
    RHI_ResourceState old_state;
    RHI_ResourceState new_state;
    uint32_t base_mip;
    uint32_t mip_count;                     /* 0 = all mip levels */
    uint32_t base_layer;
    uint32_t layer_count;                   /* 0 = all layers */
} RHI_TextureBarrier;

typedef struct RHI_BufferBarrier {
    RHI_Buffer buffer;
    RHI_ResourceState old_state;
    RHI_ResourceState new_state;
    size_t offset;
    size_t size;                            /* 0 = entire buffer */
} RHI_BufferBarrier;

typedef struct RHI_ColorAttachment {
    RHI_LoadAction load;
    RHI_StoreAction store;
    float clear_color[4];
} RHI_ColorAttachment;

typedef struct RHI_PassDesc {
    RHI_RenderTarget target;                /* Invalid handle = default swapchain */
    uint32_t color_count;
    RHI_ColorAttachment colors[RHI_MAX_COLOR_ATTACHMENTS];
    RHI_LoadAction depth_load;
    RHI_StoreAction depth_store;
    float clear_depth;
    uint32_t clear_stencil;
} RHI_PassDesc;

typedef struct RHI_Viewport {
    float x;
    float y;
    float width;
    float height;
    float min_depth;
    float max_depth;
} RHI_Viewport;

typedef struct RHI_Rect {
    int32_t x;
    int32_t y;
    uint32_t width;
    uint32_t height;
} RHI_Rect;

/* =========================================================================
 * Public API
 * ========================================================================= */

/* Device & Lifecycle */
RHI_Result rhi_create_device(const RHI_DeviceDesc *desc, RHI_Device **out_device);
void rhi_destroy_device(RHI_Device *device);
const RHI_Capabilities *rhi_get_capabilities(const RHI_Device *device);
RHI_Format rhi_get_swapchain_format(const RHI_Device *device);
RHI_Result rhi_resize(RHI_Device *device, uint32_t width, uint32_t height);
RHI_Result rhi_begin_frame(RHI_Device *device);
RHI_Result rhi_end_frame(RHI_Device *device);
RHI_Result rhi_present(RHI_Device *device);

/* Resource Creation & Updates */
RHI_Buffer rhi_create_buffer(RHI_Device *device, const RHI_BufferDesc *desc);
void rhi_destroy_buffer(RHI_Device *device, RHI_Buffer buffer);
RHI_Result rhi_update_buffer(RHI_Device *device, RHI_Buffer buffer, size_t offset, const void *data, size_t size);
RHI_Texture rhi_create_texture(RHI_Device *device, const RHI_TextureDesc *desc);
void rhi_destroy_texture(RHI_Device *device, RHI_Texture texture);
RHI_Result rhi_update_texture(RHI_Device *device, RHI_Texture texture, const RHI_TextureRegion *region, const void *data, size_t row_pitch, size_t slice_pitch);
RHI_Sampler rhi_create_sampler(RHI_Device *device, const RHI_SamplerDesc *desc);
void rhi_destroy_sampler(RHI_Device *device, RHI_Sampler sampler);
RHI_Shader rhi_create_shader(RHI_Device *device, const RHI_ShaderDesc *desc);
void rhi_destroy_shader(RHI_Device *device, RHI_Shader shader);
RHI_Pipeline rhi_create_pipeline(RHI_Device *device, const RHI_PipelineDesc *desc);
void rhi_destroy_pipeline(RHI_Device *device, RHI_Pipeline pipeline);
RHI_RenderTarget rhi_create_render_target(RHI_Device *device, const RHI_RenderTargetDesc *desc);
void rhi_destroy_render_target(RHI_Device *device, RHI_RenderTarget target);
RHI_BindGroup rhi_create_bind_group(RHI_Device *device, const RHI_BindGroupDesc *desc);
void rhi_destroy_bind_group(RHI_Device *device, RHI_BindGroup group);

/* Render Pass, Drawing, Compute & Synchronization */
void rhi_begin_pass(RHI_Device *device, const RHI_PassDesc *desc);
void rhi_end_pass(RHI_Device *device);
void rhi_set_pipeline(RHI_Device *device, RHI_Pipeline pipeline);
void rhi_set_bind_group(RHI_Device *device, uint32_t set_index, RHI_BindGroup group, uint32_t dynamic_offset_count, const uint32_t *dynamic_offsets);
void rhi_push_constants(RHI_Device *device, uint32_t stages, uint32_t offset, uint32_t size, const void *data);
void rhi_set_vertex_buffer(RHI_Device *device, uint32_t slot, RHI_Buffer buffer, size_t offset);
void rhi_set_index_buffer(RHI_Device *device, RHI_Buffer buffer, RHI_IndexType type, size_t offset);
void rhi_set_viewport(RHI_Device *device, const RHI_Viewport *viewport);
void rhi_set_scissor(RHI_Device *device, const RHI_Rect *scissor);
void rhi_draw(RHI_Device *device, uint32_t vertex_count, uint32_t instance_count, uint32_t first_vertex, uint32_t first_instance);
void rhi_draw_indirect(RHI_Device *device, RHI_Buffer indirect_buffer, size_t offset, uint32_t draw_count, uint32_t stride);
void rhi_draw_indexed(RHI_Device *device, uint32_t index_count, uint32_t instance_count, uint32_t first_index, int32_t vertex_offset, uint32_t first_instance);
void rhi_draw_indexed_indirect(RHI_Device *device, RHI_Buffer indirect_buffer, size_t offset, uint32_t draw_count, uint32_t stride);
void rhi_dispatch_compute(RHI_Device *device, uint32_t group_x, uint32_t group_y, uint32_t group_z);
void rhi_memory_barrier(RHI_Device *device, uint32_t barrier_flags);
void rhi_resource_barrier(
    RHI_Device *device,
    uint32_t texture_barrier_count,
    const RHI_TextureBarrier *texture_barriers,
    uint32_t buffer_barrier_count,
    const RHI_BufferBarrier *buffer_barriers
);

/* Convenience wrappers: backends should implement these by forwarding to rhi_resource_barrier. */
void rhi_transition_textures(RHI_Device *device, uint32_t count, const RHI_TextureBarrier *barriers);
void rhi_transition_buffers(RHI_Device *device, uint32_t count, const RHI_BufferBarrier *barriers);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_RHI_H_ */