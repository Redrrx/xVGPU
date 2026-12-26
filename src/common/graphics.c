// Run one Vulkan or GLES draw and write the requested channels.
#include "tests.h"
#include "util.h"
#include "record.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *formats[] = {"rgba8", "float", "bgra8", "srgb", "half"};

static void usage(void) {
    die("Usage: xvgpu --api vulkan|gles --test NAME --out FILE [--msaa 0|4|8] [--sample N]\n"
        "       [--format rgba8|float|half|bgra8|srgb] [--depth-format d24s8|d32s8]\n"
        "       [--tex-file FILE] [--tex-size 2..64]\n"
        "       [--verts FILE --shader interp|solid|bary|bary_np] [--frag-spv FILE]");
}

static int number(const char *key, const char *s, int lo, int hi) {
    char *end;
    long n = strtol(s, &end, 10);
    if (end == s || *end || n < lo || n > hi) die("invalid %s: %s", key, s);
    return (int)n;
}

int main(int argc, char **argv) {
    const char *test = NULL, *out = NULL, *verts_file = NULL, *shader = NULL;
    const char *frag = NULL, *texture = NULL, *fmt = NULL;
    const char *depth = NULL;
    int msaa = -1, sample = -1, n = 0;
    if (argc == 2 && !strcmp(argv[1], "--list")) { list_tests(graphics_api); return 0; }
    for (int i = 1; i < argc; i += 2) {
        if (i + 1 >= argc) usage();
        const char *k = argv[i], *v = argv[i+1];
        if (!strcmp(k, "--test")) test = v;
        else if (!strcmp(k, "--out")) out = v;
        else if (!strcmp(k, "--verts")) verts_file = v;
        else if (!strcmp(k, "--shader")) shader = v;
        else if (!strcmp(k, "--frag-spv")) frag = v;
        else if (!strcmp(k, "--format")) fmt = v;
        else if (!strcmp(k, "--depth-format")) depth = v;
        else if (!strcmp(k, "--tex-file")) texture = v;
        else if (!strcmp(k, "--tex-size")) n = number(k,v,2,64);
        else if (!strcmp(k, "--msaa")) msaa = number(k,v,0,8);
        else if (!strcmp(k, "--sample")) sample = number(k,v,0,7);
        else usage();
    }
    if (!out || (!test && !verts_file)) usage();
    const Probe *p = find_test(test ? test : "interp");
    if (!p) die("unknown test: %s (see --list)", test);
    if (!supported(p, graphics_api)) die("unsupported probe for this API: %s", p->name);
    const char *page=getenv("XVGPU_PAGE");
    if (page && !p->paged) die("--page is not supported by %s",p->name);
    if (page) probe_page=number("page",page,0,65535);
    if (p->paged && verts_file) die("%s generates its own input vertices",p->name);
    if (p->red_only && (texture || n || msaa > 0 || fmt || verts_file || frag))
        die("%s uses a fixed image and output format", p->name);
    RenderConfig c = p->draw;
    if ((c.fetch || c.image || c.read || c.source_pass || c.format>=FMT_R8 || !strcmp(p->group,"framebuffer")) &&
        (verts_file || frag || fmt))
        die("%s has a fixed geometry, shader and target format",p->name);
    if (c.read && depth) die("%s selects its own depth format",p->name);
    if (!strcmp(p->group,"depth_precision") && probe_page>0x3f80)
        die("depth pages run from 0 through 16256");
    if (!c.width) c.width = 256;
    if (!c.height) c.height = 256;
    c.msaa = msaa < 0 ? (p->needs_msaa ? 4 : 0) : msaa;
    if ((c.msaa != 0 && c.msaa != 4 && c.msaa != 8) || (p->needs_msaa && !c.msaa))
        die("invalid MSAA count for %s", p->name);
    if (sample<0 && (!strcmp(p->name,"sample_positions") || c.shading_fraction>0)) sample=0;
    if (c.msaa && (c.read || c.fetch || c.conservative)) die("unsupported: single-sample probe %s",p->name);
    if (sample>=0 && c.format==FMT_UINT) die("unsupported: integer per-sample readback");
    if (p->path == DST_READ && c.msaa) c.sample_shading = 1;
    if (depth) {
        if (p->path != STENCIL && !c.ds_mode) die("--depth-format requires a depth or stencil probe");
        if (!strcmp(depth, "d32s8")) c.ds_d32 = 1;
        else if (strcmp(depth, "d24s8") || c.ds_d32) die("invalid depth format for %s: %s", p->name, depth);
    }
    if (p->path == STENCIL || c.ds_mode)
        fprintf(stderr,"depth-format=%s\n", c.read==READ_D16 ? "d16" : c.ds_d32 ? "d32s8" : "d24s8");
    if (fmt) {
        size_t i = 0;
        while (i < sizeof(formats)/sizeof(*formats) && strcmp(fmt, formats[i])) i++;
        if (i == sizeof(formats)/sizeof(*formats)) die("unknown format: %s", fmt);
        c.format = (PixelFormat)i;
    }
    if (!strcmp(p->name, "store_half") && c.format != FMT_HALF) die("store_half requires --format half");
    if (c.logic && (c.format == FMT_HALF || c.format == FMT_FLOAT)) die("logic ops require fixed-point targets");
    if ((texture || n) && (p->path != TEXTURE || c.mip_levels)) die("texture flags require a non-mip texture test");
    if (texture && (c.source!=SOURCE_GRID || c.source_pass)) die("%s uses a generated input texture",p->name);
    if (n && p->fixed_size && n != p->fixed_size) die("%s requires a %dx%d texture",p->name,p->fixed_size,p->fixed_size);
    if (!n && p->path == TEXTURE) {
        const char *s = getenv("VGPU_TEXSZ");
        n = p->fixed_size ? p->fixed_size : s ? number("VGPU_TEXSZ", s, 2, 64) : 8;
    }
    if (sample >= 0 && (sample >= c.msaa || p->path != DRAW || c.use_ubo || c.use_xform || c.ds_mode || c.tess_eval || c.offset_viewport ||
        c.clear_sweep || c.indices || c.instance_count || c.use_indirect || c.vtx_fp16 || c.polygon_line ||
        c.load_split || c.midpass_split || c.scissor_w)) die("unsupported --sample for %s at MSAA %d",p->name,c.msaa);
    if (shader && !verts_file) die("--shader requires --verts");
    Vertex vertices[4096];
    c.verts = vertices;
    uint32_t *words=NULL;
    if (c.fetch) {
        words=fetch_data();
        c.fetch_words=words;
        c.vert_count=65536;
        c.verts=NULL;
    } else if (verts_file) {
        size_t bytes;
        void *buf = read_file(verts_file, &bytes);
        if (!buf || bytes > sizeof(vertices) || bytes % sizeof(Vertex)) die("invalid vertex file: %s", verts_file);
        c.vert_count = bytes / sizeof(Vertex);
        c.verts = buf;
        if (p->path == STENCIL || p->path == DST_READ || c.clear_sweep || c.indices || c.use_ubo || c.use_xform)
            die("unsupported --verts for %s",p->name);
        if (shader) {
            if (p->path != DRAW) die("--shader requires a non-texture draw");
            if (!strcmp(shader,"bary") || !strcmp(shader,"bary_np")) {
                c.vert_spv = "shaders/bary.vert.spv";
                c.frag_spv = !strcmp(shader,"bary") ? "shaders/bary.frag.spv" : "shaders/bary_np.frag.spv";
            } else if (!strcmp(shader,"solid") || !strcmp(shader,"interp")) {
                int solid = !strcmp(shader,"solid");
                c.vert_spv = solid ? "shaders/solid.vert.spv" : "shaders/interp.vert.spv";
                c.frag_spv = solid ? "shaders/solid.frag.spv" : "shaders/interp.frag.spv";
            } else die("unknown shader: %s", shader);
        }
    } else c.vert_count = p->geometry(vertices);
    if (!c.vert_count || (c.topology == PRIM_TRIANGLE_LIST && !c.indices && c.vert_count % 3))
        die("empty or incomplete geometry for %s", p->name);
    if (!c.line_width) c.line_width = 1;
    if (!p->mask_alpha && !c.blend && !c.logic && !c.color_write_mask) c.clear.a = 1;
    if (getenv("VGPU_FCOORD")) frag = frag ? frag : "shaders/fcoord.frag.spv";
    if (frag && (p->path == DST_READ || c.clear_sweep)) die("no custom fragment shader for %s", p->name);
    if (frag && p->bands) die("%s uses multiple fragment programs",p->name);
    if (frag) c.frag_spv = frag;
    if (graphics_api == API_GLES && (frag || (shader && !strncmp(shader, "bary", 4))))
        die("SPIR-V and hardware barycentrics require Vulkan");
    fprintf(stderr,"%s: vertices=%d msaa=%d format=%s sample=%d\n", p->name, c.vert_count, c.msaa, targets[c.format].name, sample);
    if (getenv("VGPU_CFG_DBG")) fprintf(stderr,"CFG: blend=%d vs=%s fs=%s\n", c.blend,c.vert_spv,c.frag_spv);
    Texture input = {0};
    if (p->path == TEXTURE) input = make_texture(p, n, texture);
    if (c.source_pass) c.pass_output=&input.data;
    static const char *bands[] = {"shaders/mediump_a.frag.spv", "shaders/mediump_b.frag.spv", "shaders/mediump_c.frag.spv"};
    FILE *fp = NULL;
    size_t total = 0;
    for (int i = 0; i < (p->bands ? p->bands : 1); i++) {
        if (p->bands) c.frag_spv = bands[i];
        size_t size;
        unsigned char *pixels = capture_graphics(p, &c, input, sample, &size);
        if (p->red_only) {
            int bytes = pixel_size(c.format)/4;
            size /= 4;
            for (size_t j = bytes; j < size; j += bytes) memcpy(pixels+j, pixels+4*j, bytes);
        }
        if (!fp) fp = fopen(out, "wb");
        if (!fp || fwrite(pixels, 1, size, fp) != size) die("failed to write %s", out);
        total += size;
        free(pixels);
    }
    if (fclose(fp)) die("failed to close %s", out);
    describe_draw(out,p,&c,&input,sample,graphics_api==API_GLES ? "gles" : "vulkan");
    free(words);
    free(input.data);
    if (verts_file) free((void *)c.verts);
    return 0;
}
