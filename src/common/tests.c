// Register hardware probes and build shared input primitives.
#include "tests.h"
#include "util.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned probe_page;
#define IMG_SIZE 256

static int tri(Vertex *v, int n,
               float x0, float y0, float x1, float y1, float x2, float y2,
               float r, float g, float b, float a) {
    v[n++] = (Vertex){ x0, y0, r, g, b, a };
    v[n++] = (Vertex){ x1, y1, r, g, b, a };
    v[n++] = (Vertex){ x2, y2, r, g, b, a };
    return n;
}

static int quad(Vertex *v, int n,
                float x, float y, float w, float h,
                float r, float g, float b, float a) {
    n = tri(v, n, x, y, x+w, y, x+w, y+h, r, g, b, a);
    n = tri(v, n, x, y, x+w, y+h, x, y+h, r, g, b, a);
    return n;
}

static int rotated_quad(Vertex *v, int n,
                        float cx, float cy, float size, float angle_deg,
                        float r, float g, float b, float a) {
    float rad = angle_deg * 3.14159265f / 180.0f;
    float c = cosf(rad), s = sinf(rad);
    float hs = size * 0.5f;

    float px[4], py[4];
    float dx[4] = { -hs, hs, hs, -hs };
    float dy[4] = { -hs, -hs, hs, hs };
    for (int i = 0; i < 4; i++) {
        px[i] = cx + dx[i]*c - dy[i]*s;
        py[i] = cy + dx[i]*s + dy[i]*c;
    }

    n = tri(v, n, px[0],py[0], px[1],py[1], px[2],py[2], r,g,b,a);
    n = tri(v, n, px[0],py[0], px[2],py[2], px[3],py[3], r,g,b,a);
    return n;
}

static int fullscreen(Vertex *v) {
    v[0] = (Vertex){0,0,0,0,0,1};
    v[1] = (Vertex){512,0,2,0,0,1};
    v[2] = (Vertex){0,512,0,2,0,1};
    return 3;
}

#include "raster/inputs.inc"
#include "draw/inputs.inc"
#include "interpolation/inputs.inc"
#include "setup/inputs.inc"
#include "msaa/inputs.inc"
#include "stencil/inputs.inc"
#include "blend/inputs.inc"
#include "depth/inputs.inc"
#include "texture/inputs.inc"
#include "tessellation/inputs.inc"
#include "clipping/inputs.inc"
#include "vertex_fetch/inputs.inc"
#include "depth_interpolation/inputs.inc"

#define CASE(g, id, geom, vs, fs, text, ...) { .group=#g, .name=#id, .geometry=geom, \
    .draw.vert_spv="shaders/" #vs ".vert.spv", .draw.frag_spv="shaders/" #fs ".frag.spv", \
    .description=text, __VA_ARGS__ }
#define FLOAT .draw.format=FMT_FLOAT
#define HALF .needs_half=1, FLOAT
#define TINT .draw.clear={.4f,.6f,.2f,1}
#define BLEND(mode) .draw.blend=BLEND_##mode, TINT
#define DEPTH(op) .draw.ds_mode=DS_DEPTH_TEST, .draw.clear_depth=.5f, .draw.depth_compare_op=CMP_##op
#define MASK(ref) .path=STENCIL, .mask_count=6, .draw.stencil_ref=ref
#define TEX(f) .path=TEXTURE, .filter=TEX_FILTER_##f
#define MS .needs_msaa=1, .draw.sample_shading=1

static const Probe probes[] = {
#include "alu/cases.inc"
#include "blend/cases.inc"
#include "color/cases.inc"
#include "depth/cases.inc"
#include "draw/cases.inc"
#include "filters/cases.inc"
#include "interpolation/cases.inc"
#include "lod/cases.inc"
#include "msaa/cases.inc"
#include "precision/cases.inc"
#include "raster/cases.inc"
#include "setup/cases.inc"
#include "sfu/cases.inc"
#include "stencil/cases.inc"
#include "tessellation/cases.inc"
#include "texture/cases.inc"
#include "accumulator/cases.inc"
#include "aniso_taps/cases.inc"
#include "clipping/cases.inc"
#include "comparison/cases.inc"
#include "compressed/cases.inc"
#include "conservative/cases.inc"
#include "cubemap/cases.inc"
#include "depth_bias/cases.inc"
#include "depth_interpolation/cases.inc"
#include "depth_precision/cases.inc"
#include "depth_stencil/cases.inc"
#include "float_modes/cases.inc"
#include "framebuffer/cases.inc"
#include "gather/cases.inc"
#include "integer/cases.inc"
#include "mixed_precision/cases.inc"
#include "multiplier/cases.inc"
#include "packed/cases.inc"
#include "pipeline/cases.inc"
#include "quad/cases.inc"
#include "reciprocal/cases.inc"
#include "sample_shading/cases.inc"
#include "subgroup/cases.inc"
#include "vertex_fetch/cases.inc"
#include "volume/cases.inc"
};

const Probe *find_test(const char *name) {
    for (size_t i = 0; i < sizeof(probes)/sizeof(*probes); i++)
        if (!strcmp(name, probes[i].name)) return &probes[i];
    return NULL;
}

int supported(const Probe *p, Api api) {
    if (api == API_OPENCL) return p->opencl;
    return api == API_VULKAN ? !p->gles_only : !p->vk_only;
}

void list_tests(Api api) {
    for (size_t i = 0; i < sizeof(probes)/sizeof(*probes); i++)
        if (supported(&probes[i], api))
            printf("%s\t%s\t%s\n", probes[i].group, probes[i].name, probes[i].description);
}
