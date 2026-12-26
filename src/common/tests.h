// Share probe inputs and settings across the three APIs.
#ifndef TESTS_H
#define TESTS_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    FMT_RGBA8,
    FMT_FLOAT,
    FMT_BGRA8,
    FMT_SRGB,
    FMT_HALF,
    FMT_R8,
    FMT_RG8,
    FMT_R16,
    FMT_RG16,
    FMT_RGBA16,
    FMT_R16F,
    FMT_RG16F,
    FMT_R32F,
    FMT_RG32F,
    FMT_RGB10A2,
    FMT_R11G11B10,
    FMT_RGB565,
    FMT_RGBA4,
    FMT_RGB5A1,
    FMT_UINT,
} PixelFormat;

typedef struct {
    const char *name, *scalar, *channels;
    int bytes;
} OutputFormat;
extern const OutputFormat targets[];
static inline int pixel_size(PixelFormat f) { return targets[f].bytes; }

typedef enum {
    PRIM_TRIANGLE_LIST,
    PRIM_LINE_LIST,
    PRIM_LINE_STRIP,
    PRIM_POINT_LIST,
    PRIM_TRIANGLE_STRIP,
    PRIM_TRIANGLE_FAN,
} PrimTopology;

typedef struct {
    float x, y;
    float r, g, b, a;
} Vertex;

typedef enum {
    BLEND_OFF,
    BLEND_SRC_OVER,
    BLEND_PREMUL_OVER,
    BLEND_DST_OVER,
    BLEND_SRC_IN,
    BLEND_DST_IN,
    BLEND_SRC_OUT,
    BLEND_DST_OUT,
    BLEND_SRC_ATOP,
    BLEND_DST_ATOP,
    BLEND_XOR,
    BLEND_LIGHTER,
    BLEND_COPY,
    BLEND_MULTIPLY_PREMUL,
    BLEND_CONSTANT_TINT,
} BlendMode;

typedef enum {
    LOGIC_OFF,
    LOGIC_XOR,
    LOGIC_AND,
    LOGIC_OR,
    LOGIC_INVERT,
} LogicMode;

typedef struct {
    float r, g, b, a;
} ClearColor;

typedef enum {
    DS_OFF,
    DS_DEPTH_TEST,
    DS_STENCIL_WRITE,
    DS_STENCIL_TEST,
    DS_DEPTH_STENCIL,
} DepthStencilMode;
typedef enum { OP_ADD, OP_SUBTRACT, OP_REVERSE, OP_MIN, OP_MAX } BlendOp;
typedef enum { SOURCE_GRID, SOURCE_DECODE, SOURCE_CHECKER, SOURCE_IMPULSE, SOURCE_ALPHA, SOURCE_STRIPES } TexSource;

typedef enum {
    FETCH_DEFAULT,
    FETCH_UNORM8,
    FETCH_SNORM8,
    FETCH_UINT8,
    FETCH_SINT8,
    FETCH_UNORM16,
    FETCH_SNORM16,
    FETCH_UINT16,
    FETCH_SINT16,
    FETCH_FP16,
    FETCH_RGB10A2,
    FETCH_RGB10A2_UINT,
    FETCH_RGB10A2_SNORM,
    FETCH_R11G11B10,
    FETCH_UINT32,
    FETCH_SINT32,
    FETCH_FP32
} Fetch;
typedef enum {
    IMAGE_DEFAULT,
    IMAGE_D16,
    IMAGE_D32,
    IMAGE_VOLUME,
    IMAGE_CUBE,
    IMAGE_RGB10A2,
    IMAGE_R11G11B10,
    IMAGE_RGB9E5,
    IMAGE_RGB565,
    IMAGE_RGBA4,
    IMAGE_RGB5A1,
    IMAGE_BC1,
    IMAGE_BC2,
    IMAGE_BC3,
    IMAGE_BC4,
    IMAGE_BC5,
    IMAGE_BC6H,
    IMAGE_BC7,
    IMAGE_BC1_SRGB,
    IMAGE_BC4_SNORM,
    IMAGE_BC5_SNORM,
    IMAGE_BC6H_SFLOAT,
    IMAGE_BC7_SRGB
} ImageSource;
typedef enum { READ_COLOR, READ_D16, READ_D24, READ_D32, READ_STENCIL } Attachment;
typedef enum { FP_DEFAULT, FP_KEEP, FP_FLUSH, FP_RTE, FP_RTZ, FP_SPECIAL } FloatMode;
extern const char *image_names[], *fetch_names[];
typedef struct {
    int width, height;
    int msaa;
    PixelFormat format;
    const Vertex *verts;
    int vert_count;
    const char *vert_spv;
    const char *frag_spv;
    PrimTopology topology;
    float line_width;
    BlendMode blend;
    BlendOp blend_op;
    LogicMode logic;
    int color_write_mask;
    ClearColor clear;
    DepthStencilMode ds_mode;
    int stencil_ref;
    float clear_depth;
    int clear_stencil;
    int scissor_x, scissor_y;
    int scissor_w, scissor_h;
    int stencil_pass_op;
    int stencil_back_pass_op;
    int stencil_cmp_op;
    int stencil_mask_repeat;
    int stencil_compare_mask;
    int stencil_write_mask;
    float blend_constant[4];
    int use_blend_constant;
    int alpha_to_coverage;
    int depth_compare_op;
    int clear_sweep;
    int sample_shading;
    int stencil_write_ref;
    const uint16_t *indices;
    int index_count;
    float vs_xform[9];
    int use_xform;
    int load_split;
    int tex_r8;
    int tex_half;
    int tex_float, tex_u16, tex_srgb;
    TexSource source;
    int tagged_levels, dither, offset_viewport;
    float lod_min, lod_max, lod_bias;
    const char *tess_eval;
    const char *tess_control;
    Fetch fetch;
    ImageSource image;
    Attachment read;
    FloatMode float_mode;
    int fp_bits, subgroup, conservative, clipped;
    int source_pass, aniso_limit;
    void **pass_output;
    float depth_constant, depth_slope, shading_fraction;
    const uint32_t *fetch_words;
    int blur_weights;
    int anisotropic;
    int use_ubo;
    int ds_d32;
    int instance_count;
    int use_indirect;
    int polygon_line;
    int vtx_fp16;
    int mip_levels;
    float force_lod;
    int midpass_split;
    int midpass_viewport;
} RenderConfig;

typedef enum {
    TEX_FILTER_NEAREST,
    TEX_FILTER_LINEAR,
    TEX_FILTER_MIP_NEAREST,
    TEX_FILTER_MIP_LINEAR,
} TexFilter;

typedef enum {
    TEX_ADDR_CLAMP_EDGE,
    TEX_ADDR_REPEAT,
    TEX_ADDR_MIRROR,
    TEX_ADDR_CLAMP_BORDER,
} TexAddr;

typedef enum {
    STENCIL_OP_REPLACE = 0,
    STENCIL_OP_INCR_CLAMP,
    STENCIL_OP_DECR_CLAMP,
    STENCIL_OP_INVERT,
    STENCIL_OP_INCR_WRAP,
    STENCIL_OP_DECR_WRAP,
    STENCIL_OP_ZERO,
    STENCIL_OP_KEEP,
} StencilPassOp;

typedef enum {
    STENCIL_CMP_EQUAL = 0,
    STENCIL_CMP_NOTEQUAL,
    STENCIL_CMP_LESS,
    STENCIL_CMP_GREATER,
    STENCIL_CMP_LEQUAL,
    STENCIL_CMP_GEQUAL,
    STENCIL_CMP_NEVER,
    STENCIL_CMP_ALWAYS,
} StencilCmpOp;

typedef enum { API_VULKAN, API_GLES, API_OPENCL } Api;
typedef enum { CMP_NEVER, CMP_LESS, CMP_EQUAL, CMP_LESS_OR_EQUAL,
               CMP_GREATER, CMP_NOT_EQUAL, CMP_GREATER_OR_EQUAL, CMP_ALWAYS } Compare;

typedef enum { DRAW, TEXTURE, STENCIL, DST_READ } Path;
typedef struct {
    const char *group, *name, *description;
    int (*geometry)(Vertex *);
    Path path;
    TexFilter filter;
    TexAddr address;
    int mask_count;
    int fixed_size;
    int needs_half;
    int needs_msaa;
    int vk_only, opencl;
    int red_only, bands;
    int gles_only, paged, mask_alpha;
    const char *columns;
    RenderConfig draw;
} Probe;

extern unsigned probe_page;
const Probe *find_test(const char *name);
int supported(const Probe *probe, Api api);
void list_tests(Api api);

typedef struct {
    int width, height;
    void *data;
} Texture;

size_t texture_bytes(const RenderConfig *c, int w, int h);
int block_bytes(ImageSource image);
uint32_t *fetch_data(void);
const float *tap_values(int mode);
Texture make_texture(const Probe *p, int size, const char *file);
extern const float blur_taps[16];
extern const Api graphics_api;
void *capture_graphics(const Probe *p, const RenderConfig *c, Texture tex, int sample, size_t *size);
#endif
