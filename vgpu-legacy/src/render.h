#ifndef RENDER_H
#define RENDER_H

#include "vk_setup.h"
#include <stdint.h>

/* What format to render in */
typedef enum {
    FMT_RGBA8,   /* VK_FORMAT_R8G8B8A8_UNORM — 4 bytes/pixel */
    FMT_FLOAT,   /* VK_FORMAT_R32G32B32A32_SFLOAT — 16 bytes/pixel */
    FMT_BGRA8,   /* VK_FORMAT_B8G8R8A8_UNORM — Canvas2D default on x86 */
    FMT_SRGB,    /* VK_FORMAT_R8G8B8A8_SRGB */
} PixelFormat;

/* Primitive topology — selects rasterization path (triangles/lines/points). */
typedef enum {
    PRIM_TRIANGLE_LIST,
    PRIM_LINE_LIST,
    PRIM_LINE_STRIP,
    PRIM_POINT_LIST,
    PRIM_TRIANGLE_STRIP,
    PRIM_TRIANGLE_FAN,
} PrimTopology;

/* Vertex with position + color */
typedef struct {
    float x, y;       /* pixel coordinates */
    float r, g, b, a; /* color (ignored by solid shader) */
} Vertex;

/* Blend mode selector — Canvas2D globalCompositeOperation modes that can be
 * expressed via standard Vulkan blend factor pairs (no VK_EXT_blend_advanced).
 * All use blend_op = ADD unless noted. */
typedef enum {
    BLEND_OFF,                /* no blending */
    BLEND_SRC_OVER,           /* SRC_ALPHA, ONE_MINUS_SRC_ALPHA */
    BLEND_PREMUL_OVER,        /* ONE, ONE_MINUS_SRC_ALPHA */
    BLEND_DST_OVER,           /* ONE_MINUS_DST_ALPHA, ONE */
    BLEND_SRC_IN,             /* DST_ALPHA, ZERO */
    BLEND_DST_IN,             /* ZERO, SRC_ALPHA */
    BLEND_SRC_OUT,            /* ONE_MINUS_DST_ALPHA, ZERO */
    BLEND_DST_OUT,            /* ZERO, ONE_MINUS_SRC_ALPHA */
    BLEND_SRC_ATOP,           /* DST_ALPHA, ONE_MINUS_SRC_ALPHA */
    BLEND_DST_ATOP,           /* ONE_MINUS_DST_ALPHA, SRC_ALPHA */
    BLEND_XOR,                /* ONE_MINUS_DST_ALPHA, ONE_MINUS_SRC_ALPHA */
    BLEND_LIGHTER,            /* ONE, ONE  (additive) */
    BLEND_COPY,               /* ONE, ZERO */
    BLEND_MULTIPLY_PREMUL,    /* DST_COLOR, ONE_MINUS_SRC_ALPHA */
    BLEND_CONSTANT_TINT,      /* CONSTANT_COLOR, ONE_MINUS_CONSTANT_COLOR */
} BlendMode;

/* Logic op — alternative to blending for some 2D APIs (XOR etc). */
typedef enum {
    LOGIC_OFF,
    LOGIC_XOR,
    LOGIC_AND,
    LOGIC_OR,
    LOGIC_INVERT,
} LogicMode;

/* Clear color for the render pass — visible to blend tests so we can
 * verify NV's clear → blend chain matches LV's. */
typedef struct {
    float r, g, b, a;
} ClearColor;

/* Depth/stencil mode for 2D-clip-style tests. */
typedef enum {
    DS_OFF,            /* no depth/stencil attachment */
    DS_DEPTH_TEST,     /* depth test enabled, write enabled, LESS */
    DS_STENCIL_WRITE,  /* stencil write to refValue, no color output */
    DS_STENCIL_TEST,   /* color output gated by stencil == refValue */
    DS_DEPTH_STENCIL,  /* both enabled */
} DepthStencilMode;

/* Config for one render pass */
typedef struct {
    int width, height;        /* render target size (256) */
    int msaa;                 /* 0, 4, or 8 */
    PixelFormat format;
    const Vertex *verts;      /* triangle list */
    int vert_count;
    const char *vert_spv;     /* path to .spv file */
    const char *frag_spv;
    PrimTopology topology;    /* triangle / line / point */
    float line_width;         /* line width in pixels (default 1.0) */
    BlendMode blend;          /* BLEND_OFF disables blending */
    LogicMode logic;          /* LOGIC_OFF disables logic op */
    int color_write_mask;     /* 0 = use 0xF default. Else 4 bits R G B A. */
    ClearColor clear;         /* zero-init = transparent black */
    DepthStencilMode ds_mode; /* DS_OFF disables depth/stencil */
    int stencil_ref;          /* reference value for STENCIL_WRITE/TEST */
    float clear_depth;        /* depth clear value, default 1.0 */
    int clear_stencil;        /* stencil clear value, default 0 */
    int scissor_x, scissor_y; /* scissor rect, w==0 means full viewport */
    int scissor_w, scissor_h;
    int stencil_pass_op;       /* StencilPassOp; 0 = REPLACE default; applied to front */
    int stencil_back_pass_op;  /* StencilPassOp + 1; 0 = mirror front */
    int stencil_cmp_op;        /* StencilCmpOp;  0 = EQUAL default */
    int stencil_mask_repeat;   /* mask draw count; 0 or 1 = once */
    int stencil_compare_mask;  /* 0 = 0xFF (full); else bit mask used in compare */
    int stencil_write_mask;    /* 0 = inherit; -1 = 0 (no writes); else bit mask */
    /* Dynamic blend constants for BLEND_FACTOR_CONSTANT_COLOR family. */
    float blend_constant[4];
    int use_blend_constant;    /* nonzero = set via vkCmdSetBlendConstants */
    int alpha_to_coverage;     /* nonzero enables A2C in MSAA pipeline */
    int depth_compare_op;      /* VkCompareOp value direct; 0 = use LESS default */
    /* Indexed draw: when index_count > 0, use vkCmdDrawIndexed. */
    const uint16_t *indices;
    int index_count;
    /* Vertex-shader 3x3 transform applied to position before NDC. Stored in
     * column-major form. All zeros (default) = no transform. */
    float vs_xform[9];
    int use_xform;
    /* When >0, splits the draw into two render passes: pass-1 clears and draws
     * the first `load_split` vertices; pass-2 uses LOAD_OP_LOAD and draws the
     * remainder. Result should match a single CLEAR+pass render. */
    int load_split;
    /* When nonzero, the sampled texture is uploaded as VK_FORMAT_R8_UNORM
     * (single-channel glyph/coverage mask, as Skia uses for text). */
    int tex_r8;
    /* When nonzero, vertex shader reads {vec2 size; vec4 fill} from a UBO
     * (set=0,binding=0) instead of a push constant — matches Skia's paint
     * uniform layout. Output must be identical to the push-constant path. */
    int use_ubo;
    /* When nonzero, depth/stencil attachment uses VK_FORMAT_D32_SFLOAT_S8_UINT
     * instead of the default D24_UNORM_S8_UINT. */
    int ds_d32;
    /* When > 1, draw is issued with this instanceCount; the vertex shader
     * offsets each instance by gl_InstanceIndex (Skia batches via instancing). */
    int instance_count;
    /* When nonzero, the draw is issued via vkCmdDrawIndirect reading the
     * draw params from a buffer (Skia batch submission). Output ≡ direct draw. */
    int use_indirect;
    /* When nonzero, rasterize with VK_POLYGON_MODE_LINE (wireframe edges). */
    int polygon_line;
    /* When nonzero, vertex position is fed as R16G16_SFLOAT (half) instead of
     * R32G32_SFLOAT. Geometry must be fp16-exact so positions are unchanged. */
    int vtx_fp16;
    /* Mipmap test: when > 1, create texture with N mip levels (box-downsample
     * from level 0 on CPU). Sampler will use TEX_FILTER_MIP_* mipmap mode. */
    int mip_levels;
    /* When mip_levels>1, force specific LOD via textureLod() in shader.
     * -1 = use auto-LOD via UV gradient. */
    float force_lod;
    /* When >0, after `midpass_split` vertices, run vkCmdSetScissor with the
     * scissor_*-rect from cfg, then draw the rest in the SAME render pass.
     * Tests dynamic scissor change mid-pass (Skia pattern). */
    int midpass_split;
    /* When >0, after `midpass_split` vertices, also call vkCmdSetViewport
     * with a half-size viewport. Tests dynamic viewport change mid-pass. */
    int midpass_viewport;
} RenderConfig;

/* Render and return pixel data. Caller frees the returned buffer.
   *out_size is set to the buffer size in bytes. */
void *render_test(VGPUContext *ctx, const RenderConfig *cfg, size_t *out_size);

/* Render with MSAA, no resolve, then extract a single sample slot.
   sample_index in [0, msaa). Caller frees. */
void *render_test_per_sample(VGPUContext *ctx, const RenderConfig *cfg,
                             int sample_index, size_t *out_size);

/* Texture filter for textured tests. */
typedef enum {
    TEX_FILTER_NEAREST,
    TEX_FILTER_LINEAR,
    TEX_FILTER_MIP_NEAREST,   /* NEAREST_MIPMAP_NEAREST */
    TEX_FILTER_MIP_LINEAR,    /* LINEAR_MIPMAP_LINEAR (trilinear) */
} TexFilter;

/* Texture address mode (wrap). */
typedef enum {
    TEX_ADDR_CLAMP_EDGE,
    TEX_ADDR_REPEAT,
    TEX_ADDR_MIRROR,
    TEX_ADDR_CLAMP_BORDER,
} TexAddr;

/* Render geometry sampling a 2D texture. The Vertex slot's r,g are interpreted
 * as u,v texcoords; b,a are ignored. Texture is RGBA8 UNORM. */
void *render_test_textured(VGPUContext *ctx, const RenderConfig *cfg,
                           const uint8_t *tex_data, int tex_w, int tex_h,
                           TexFilter filter, size_t *out_size);

/* Same as render_test_textured but with selectable address (wrap) mode. */
void *render_test_textured_addr(VGPUContext *ctx, const RenderConfig *cfg,
                                const uint8_t *tex_data, int tex_w, int tex_h,
                                TexFilter filter, TexAddr addr,
                                size_t *out_size);

/* Stencil-clip 2D mask test: two draws in one render pass.
 *   Pass 1 (mask_count vertices, color disabled): writes stencil = ref.
 *   Pass 2 (remaining vertices, color enabled): stencil-test EQ ref.
 * Result is the content drawn only inside the mask shape. */
void *render_test_stencil_clip(VGPUContext *ctx, const RenderConfig *cfg,
                               int mask_count, int stencil_ref,
                               size_t *out_size);

/* Subpass self-dependency + input attachment test (advanced blend pattern). */
void *render_test_dst_read(VGPUContext *ctx, const RenderConfig *cfg, size_t *out_size);

/* Stencil op selector for the mask pipeline. Read by render_test_stencil_clip
 * via cfg->stencil_pass_op (default = REPLACE). */
typedef enum {
    STENCIL_OP_REPLACE = 0,    /* default for compatibility */
    STENCIL_OP_INCR_CLAMP,
    STENCIL_OP_DECR_CLAMP,
    STENCIL_OP_INVERT,
    STENCIL_OP_INCR_WRAP,
    STENCIL_OP_DECR_WRAP,
    STENCIL_OP_ZERO,
    STENCIL_OP_KEEP,
} StencilPassOp;

/* Stencil compare op for the content pipeline. Read via cfg->stencil_cmp_op. */
typedef enum {
    STENCIL_CMP_EQUAL = 0,     /* default */
    STENCIL_CMP_NOTEQUAL,
    STENCIL_CMP_LESS,
    STENCIL_CMP_GREATER,
    STENCIL_CMP_LEQUAL,
    STENCIL_CMP_GEQUAL,
    STENCIL_CMP_NEVER,
    STENCIL_CMP_ALWAYS,
} StencilCmpOp;

#endif
