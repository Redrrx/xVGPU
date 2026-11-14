#include "vk_setup.h"
#include "render.h"
#include "tests.h"
#include "util.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

/* Show command options. */
static void usage(void) {
    fprintf(stderr,
        "Usage: vgpu_probe --test <name> [--msaa 0|4|8] [--format rgba8|float] [--sample N] --out <file>\n"
        "       vgpu_probe --verts <file> --shader <interp|bary|solid> [--format ...] --out <file>\n"
        "Tests: edge_sweep, quads, interp, interp2, bary, lines, line_strip, points\n"
        "Verts file: binary, N triangles × 3 verts × 6 floats (x,y,r,g,b,a)\n"
        "--frag-spv PATH: override the selected fragment shader with a SPIR-V file.\n"
        "--tex-file PATH: raw square RGBA8 source (R8 for texture_r8), exact byte count required.\n"
        "--tex-size N: source width/height in [2,64]; default VGPU_TEXSZ or 8.\n"
        "Texture flags require a texture test other than mip_nearest.\n"
        "--sample N: with --msaa, dump only sample N (no resolve). N in [0, msaa).\n");
    exit(1);
}

/* Check the texture size. */
static int parse_texture_size(const char *value, const char *source) {
    char *end;
    errno = 0;
    long n = strtol(value, &end, 10);
    if (errno || end == value || *end != '\0' || n < 2 || n > 64)
        die("%s must be an integer in [2,64] (got '%s')", source, value);
    return (int)n;
}

/* Load texture bytes from a file. */
static void read_texture_file(const char *path, uint8_t *data, size_t expected) {
    FILE *f = fopen(path, "rb");
    if (!f) die("can't read texture file: %s", path);
    size_t bytes = fread(data, 1, expected, f);
    int extra = fgetc(f);
    int failed = ferror(f);
    fclose(f);
    if (failed) die("failed to read texture file: %s", path);
    if (bytes != expected || extra != EOF)
        die("texture file %s must contain exactly %zu bytes", path, expected);
}

/* Make a color pattern for texture tests. */
static void make_test_texture(uint8_t *out, int tw, int th) {
    int opaque_a = getenv("VGPU_TEX_OPAQUE") != NULL;
    for (int y = 0; y < th; y++) {
        for (int x = 0; x < tw; x++) {
            int i = (y * tw + x) * 4;
            out[i+0] = (uint8_t)((x * 255) / (tw - 1));
            out[i+1] = (uint8_t)((y * 255) / (th - 1));
            out[i+2] = (uint8_t)(((x + y) * 255) / (tw + th - 2));
            out[i+3] = opaque_a ? 255 : (((x ^ y) & 1) ? 255 : 128);
        }
    }
}

/* Make two triangles that fill the image. */
static int make_texture_geom(Vertex *v) {
    int n = 0;
    v[n++] = (Vertex){ 0,   0,   0, 0, 0, 1 };
    v[n++] = (Vertex){ 256, 0,   1, 0, 0, 1 };
    v[n++] = (Vertex){ 256, 256, 1, 1, 0, 1 };
    v[n++] = (Vertex){ 0,   0,   0, 0, 0, 1 };
    v[n++] = (Vertex){ 256, 256, 1, 1, 0, 1 };
    v[n++] = (Vertex){ 0,   256, 0, 1, 0, 1 };
    return n;
}

/* Make a shape that samples beyond the texture edges. */
static int make_wrap_geom(Vertex *v) {
    int n = 0;
    v[n++] = (Vertex){ 0,   0,   -1, -1, 0, 1 };
    v[n++] = (Vertex){ 256, 0,    2, -1, 0, 1 };
    v[n++] = (Vertex){ 256, 256,  2,  2, 0, 1 };
    v[n++] = (Vertex){ 0,   0,   -1, -1, 0, 1 };
    v[n++] = (Vertex){ 256, 256,  2,  2, 0, 1 };
    v[n++] = (Vertex){ 0,   256, -1,  2, 0, 1 };
    return n;
}

/* Run one render test and save its pixels. */
int main(int argc, char **argv) {
    const char *test_name = NULL;
    const char *out_path = NULL;
    const char *verts_file = NULL;
    const char *shader_name = NULL;
    const char *frag_spv_file = NULL;
    const char *tex_file = NULL;
    int tex_size = 0;
    int msaa = 0;
    int sample = -1;
    PixelFormat format = FMT_RGBA8;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--test") == 0 && i+1 < argc) test_name = argv[++i];
        else if (strcmp(argv[i], "--out") == 0 && i+1 < argc) out_path = argv[++i];
        else if (strcmp(argv[i], "--msaa") == 0 && i+1 < argc) msaa = atoi(argv[++i]);
        else if (strcmp(argv[i], "--sample") == 0 && i+1 < argc) sample = atoi(argv[++i]);
        else if (strcmp(argv[i], "--verts") == 0 && i+1 < argc) verts_file = argv[++i];
        else if (strcmp(argv[i], "--shader") == 0 && i+1 < argc) shader_name = argv[++i];
        else if (strcmp(argv[i], "--frag-spv") == 0 && i+1 < argc) frag_spv_file = argv[++i];
        else if (strcmp(argv[i], "--tex-file") == 0 && i+1 < argc) tex_file = argv[++i];
        else if (strcmp(argv[i], "--tex-size") == 0 && i+1 < argc)
            tex_size = parse_texture_size(argv[++i], "--tex-size");
        else if (strcmp(argv[i], "--format") == 0 && i+1 < argc) {
            const char *f = argv[i+1];
            if (strcmp(f, "float") == 0)      format = FMT_FLOAT;
            else if (strcmp(f, "bgra8") == 0) format = FMT_BGRA8;
            else if (strcmp(f, "srgb") == 0)  format = FMT_SRGB;
            i++;
        }
        else usage();
    }
    if (!out_path) usage();
    if (!test_name && !verts_file) usage();

    /* Choose the test and its shapes. */
    Vertex verts[4096];
    int vert_count = 0;

    int is_texture_test = test_name && (strcmp(test_name, "texture_nearest") == 0 ||
                                        strcmp(test_name, "texture_linear") == 0 ||
                                        strcmp(test_name, "texture_r8") == 0 ||
                                        strcmp(test_name, "mip_nearest") == 0 ||
                                        strcmp(test_name, "uvout") == 0 ||
                                        strcmp(test_name, "blur_nearest") == 0 ||
                                        strcmp(test_name, "blur_linear") == 0 ||
                                        strcmp(test_name, "texture_manual") == 0 ||
                                        strcmp(test_name, "wrap_repeat") == 0 ||
                                        strcmp(test_name, "wrap_mirror") == 0 ||
                                        strcmp(test_name, "wrap_border") == 0);
    int is_mip_test = is_texture_test && strcmp(test_name, "mip_nearest") == 0;
    int is_r8 = is_texture_test && strcmp(test_name, "texture_r8") == 0;
    if ((tex_file || tex_size) && (!is_texture_test || is_mip_test))
        die("--tex-file and --tex-size require a texture test other than mip_nearest");
    uint8_t tex[64 * 64 * 4];
    uint8_t tex_r8_data[64 * 64];
    if (is_texture_test && !is_mip_test) {
        if (!tex_size) {
            const char *env_size = getenv("VGPU_TEXSZ");
            tex_size = env_size ? parse_texture_size(env_size, "VGPU_TEXSZ") : 8;
        }
        if (tex_file)
            read_texture_file(tex_file, is_r8 ? tex_r8_data : tex,
                              (size_t)tex_size * tex_size * (is_r8 ? 1 : 4));
    }
    int is_wrap_test = test_name && (strcmp(test_name, "wrap_repeat") == 0 ||
                                     strcmp(test_name, "wrap_mirror") == 0 ||
                                     strcmp(test_name, "wrap_border") == 0);
    int is_blur_test = test_name && (strcmp(test_name, "blur_nearest") == 0 ||
                                     strcmp(test_name, "blur_linear") == 0);
    int is_stencil_clip = test_name && (
        strcmp(test_name, "stencil_clip") == 0 ||
        strcmp(test_name, "stencil_twosided") == 0 ||
        strcmp(test_name, "stencil_incr") == 0 ||
        strcmp(test_name, "stencil_decr") == 0 ||
        strcmp(test_name, "stencil_invert") == 0 ||
        strcmp(test_name, "stencil_incr_wrap") == 0 ||
        strcmp(test_name, "stencil_decr_wrap") == 0 ||
        strcmp(test_name, "stencil_zero") == 0 ||
        strcmp(test_name, "stencil_keep") == 0 ||
        strcmp(test_name, "stencil_less") == 0 ||
        strcmp(test_name, "stencil_greater") == 0 ||
        strcmp(test_name, "stencil_leq") == 0 ||
        strcmp(test_name, "stencil_geq") == 0 ||
        strcmp(test_name, "stencil_never") == 0 ||
        strcmp(test_name, "stencil_notequal") == 0 ||
        strcmp(test_name, "stencil_mask_lo4") == 0 ||
        strcmp(test_name, "stencil_wmask") == 0);

    if (verts_file) {
        size_t fsize;
        uint8_t *data = read_file(verts_file, &fsize);
        if (!data) die("can't read %s", verts_file);
        vert_count = fsize / sizeof(Vertex);
        if (vert_count > 4096) die("too many vertices (%d)", vert_count);
        memcpy(verts, data, vert_count * sizeof(Vertex));
        free(data);
        if (!shader_name) shader_name = "interp";
    } else if (is_texture_test) {
        if (is_wrap_test) {
            vert_count = make_wrap_geom(verts);
        } else {
            vert_count = make_texture_geom(verts);
        }
        shader_name = is_blur_test ? "blur"
            : (strcmp(test_name, "texture_manual") == 0 ? "tex_manual"
            : (strcmp(test_name, "texture_r8") == 0 ? "tex_r8"
            : (strcmp(test_name, "mip_nearest") == 0 ? "tex_lod"
            : (strcmp(test_name, "uvout") == 0 ? "uvout" : "tex"))));
    } else if (test_name && (strcmp(test_name, "depth_test") == 0 ||
                             strcmp(test_name, "depth_d32") == 0 ||
                             strcmp(test_name, "depth_lequal") == 0 ||
                             strcmp(test_name, "depth_greater") == 0 ||
                             strcmp(test_name, "depth_equal") == 0 ||
                             strcmp(test_name, "depth_geq") == 0 ||
                             strcmp(test_name, "depth_notequal") == 0 ||
                             strcmp(test_name, "depth_always") == 0 ||
                             strcmp(test_name, "depth_never") == 0 ||
                             strcmp(test_name, "scissor") == 0 ||
                             strcmp(test_name, "logic_xor") == 0 ||
                             strcmp(test_name, "logic_invert") == 0 ||
                             strcmp(test_name, "color_mask_rgb") == 0 ||
                             strcmp(test_name, "color_mask_r") == 0)) {
        vert_count = find_test("quads")(verts);
        shader_name = NULL;
    } else if (test_name && strcmp(test_name, "alu") == 0) {
        vert_count = make_texture_geom(verts);
        shader_name = "alu";
    } else if (test_name && strcmp(test_name, "usqrt") == 0) {
        vert_count = make_texture_geom(verts);
        shader_name = "usqrt";
    } else if (test_name && strncmp(test_name, "bsweep_", 7) == 0) {
        vert_count = find_test(test_name)(verts);
        shader_name = "bsweep";
    } else if (test_name && strcmp(test_name, "atansweep") == 0) {
        vert_count = make_texture_geom(verts);
        shader_name = "atansweep";
    } else if (test_name && strcmp(test_name, "atan2grid") == 0) {
        vert_count = make_texture_geom(verts);
        shader_name = "atan2grid";
    } else if (test_name && strcmp(test_name, "rcpd") == 0) {
        vert_count = make_texture_geom(verts);
        shader_name = "rcpd";
    } else if (test_name && strcmp(test_name, "reduce") == 0) {
        vert_count = make_texture_geom(verts);
        shader_name = "reduce";
    } else if (test_name && strcmp(test_name, "reduce2") == 0) {
        vert_count = make_texture_geom(verts);
        shader_name = "reduce2";
    } else if (test_name && strcmp(test_name, "reduce3") == 0) {
        vert_count = make_texture_geom(verts);
        shader_name = "reduce3";
    } else {
        TestFunc test_fn = find_test(test_name);
        if (!test_fn) die("unknown test: %s", test_name);
        vert_count = test_fn(verts);
        shader_name = NULL;
    }

    printf("Vertices: %d, msaa=%d, format=%s%s",
           vert_count, msaa, format == FMT_FLOAT ? "float" : "rgba8",
           sample >= 0 ? "" : "\n");
    if (sample >= 0) printf(", sample=%d\n", sample);

    /* Pick shaders */
    const char *vert_spv, *frag_spv;
    const char *sn = shader_name ? shader_name : test_name;
    if (strcmp(sn, "tex") == 0) {
        vert_spv = "shaders/tex.vert.spv";
        frag_spv = "shaders/tex.frag.spv";
    } else if (strcmp(sn, "tex_manual") == 0) {
        vert_spv = "shaders/tex.vert.spv";
        frag_spv = "shaders/tex_manual.frag.spv";
    } else if (strcmp(sn, "tex_r8") == 0) {
        vert_spv = "shaders/tex.vert.spv";
        frag_spv = "shaders/tex_r8.frag.spv";
    } else if (strcmp(sn, "tex_lod") == 0) {
        vert_spv = "shaders/tex.vert.spv";
        frag_spv = "shaders/tex_lod.frag.spv";
    } else if (strcmp(sn, "uvout") == 0) {
        vert_spv = "shaders/tex.vert.spv";
        frag_spv = "shaders/uvout.frag.spv";
    } else if (strcmp(sn, "ubo") == 0) {
        vert_spv = "shaders/interp_ubo.vert.spv";
        frag_spv = "shaders/interp.frag.spv";
    } else if (strcmp(sn, "instanced") == 0) {
        vert_spv = "shaders/interp_inst.vert.spv";
        frag_spv = "shaders/interp.frag.spv";
    } else if (strcmp(sn, "indirect") == 0 || strcmp(sn, "envtri") == 0) {
        vert_spv = "shaders/interp.vert.spv";
        frag_spv = "shaders/interp.frag.spv";
    } else if (strcmp(sn, "blur") == 0) {
        vert_spv = "shaders/tex.vert.spv";
        frag_spv = "shaders/blur.frag.spv";
    } else if (strcmp(sn, "interp") == 0 || strcmp(sn, "interp2") == 0 ||
        strcmp(sn, "lines") == 0 || strcmp(sn, "line_strip") == 0 ||
        strcmp(sn, "lines_wide") == 0 || strcmp(sn, "lines_w5") == 0 ||
        strcmp(sn, "points") == 0 || strcmp(sn, "blend") == 0 ||
        strcmp(sn, "blend_premul") == 0 || strcmp(sn, "a2c") == 0 ||
        strncmp(sn, "blend_", 6) == 0 ||
        strcmp(sn, "discard") == 0 ||
        strcmp(sn, "tri_strip") == 0 || strcmp(sn, "tri_fan") == 0 ||
        strcmp(sn, "indexed_tri") == 0 || strcmp(sn, "indexed_quad") == 0 ||
        strcmp(sn, "xform_identity") == 0 || strcmp(sn, "xform_translate") == 0 ||
        strcmp(sn, "xform_scale") == 0 || strcmp(sn, "xform_rotate") == 0 ||
        strcmp(sn, "load_split") == 0 ||
        strcmp(sn, "midpass_scissor") == 0 ||
        strcmp(sn, "midpass_viewport") == 0 ||
        strcmp(sn, "midpass_both") == 0 ||
        strcmp(sn, "clipped_tri") == 0 ||
        strcmp(sn, "subpixel_tris") == 0 ||
        strcmp(sn, "polygon_line") == 0 ||
        strcmp(sn, "vtx_fp16") == 0 ||
        strcmp(sn, "dst_read") == 0) {
        int is_xform = (strncmp(sn, "xform_", 6) == 0);
        int is_discard = (strcmp(sn, "discard") == 0);
        vert_spv = is_xform ? "shaders/interp_xform.vert.spv"
                            : "shaders/interp.vert.spv";
        frag_spv = is_discard ? "shaders/discard.frag.spv"
                              : "shaders/interp.frag.spv";
    } else if (strcmp(sn, "bary") == 0) {
        vert_spv = "shaders/bary.vert.spv";
        frag_spv = "shaders/bary.frag.spv";
    } else if (strcmp(sn, "bary_np") == 0) {
        vert_spv = "shaders/bary.vert.spv";
        frag_spv = "shaders/bary_np.frag.spv";
    } else if (strcmp(sn, "alu") == 0) {
        vert_spv = "shaders/solid.vert.spv";
        frag_spv = "shaders/alu.frag.spv";
    } else if (strcmp(sn, "usqrt") == 0) {
        vert_spv = "shaders/solid.vert.spv";
        frag_spv = "shaders/usqrt.frag.spv";
    } else if (strcmp(sn, "bsweep") == 0) {
        vert_spv = "shaders/interp.vert.spv";
        frag_spv = "shaders/bsweep.frag.spv";
    } else if (strcmp(sn, "atansweep") == 0) {
        vert_spv = "shaders/solid.vert.spv";
        frag_spv = "shaders/atan_sweep.frag.spv";
    } else if (strcmp(sn, "atan2grid") == 0) {
        vert_spv = "shaders/solid.vert.spv";
        frag_spv = "shaders/atan2grid.frag.spv";
    } else if (strcmp(sn, "rcpd") == 0) {
        vert_spv = "shaders/solid.vert.spv";
        frag_spv = "shaders/rcpd.frag.spv";
    } else if (strcmp(sn, "reduce") == 0) {
        vert_spv = "shaders/solid.vert.spv";
        frag_spv = "shaders/reduce.frag.spv";
    } else if (strcmp(sn, "reduce2") == 0) {
        vert_spv = "shaders/solid.vert.spv";
        frag_spv = "shaders/reduce2.frag.spv";
    } else if (strcmp(sn, "reduce3") == 0) {
        vert_spv = "shaders/solid.vert.spv";
        frag_spv = "shaders/reduce3.frag.spv";
    } else {
        vert_spv = "shaders/solid.vert.spv";
        frag_spv = "shaders/solid.frag.spv";
    }
    if (getenv("VGPU_FCOORD")) {
        frag_spv = "shaders/fcoord.frag.spv";
    }
    if (frag_spv_file) frag_spv = frag_spv_file;

    /* Choose triangles, lines, or points. */
    PrimTopology topo = PRIM_TRIANGLE_LIST;
    float line_w = 1.0f;
    if (test_name) {
        if (strcmp(test_name, "lines") == 0)      topo = PRIM_LINE_LIST;
        else if (strcmp(test_name, "line_strip") == 0) topo = PRIM_LINE_STRIP;
        else if (strcmp(test_name, "points") == 0)     topo = PRIM_POINT_LIST;
        else if (strcmp(test_name, "lines_wide") == 0) { topo = PRIM_LINE_LIST; line_w = 3.0f; }
        else if (strcmp(test_name, "lines_w5") == 0)   { topo = PRIM_LINE_LIST; line_w = 5.0f; }
        else if (strcmp(test_name, "tri_strip") == 0)  topo = PRIM_TRIANGLE_STRIP;
        else if (strcmp(test_name, "tri_fan") == 0)    topo = PRIM_TRIANGLE_FAN;
    }

    /* Set color blending and drawing options. */
    BlendMode blend = BLEND_OFF;
    float blend_k[4] = {0,0,0,0};
    int use_bc = 0;
    LogicMode logic = LOGIC_OFF;
    ClearColor clear = {0, 0, 0, 1};
    DepthStencilMode ds_mode = DS_OFF;
    int sx = 0, sy = 0, sw = 0, sh = 0;
    int color_mask = 0;
    if (test_name) {
        if (strcmp(test_name, "blend") == 0) {
            blend = BLEND_SRC_OVER;
            clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_premul") == 0) {
            blend = BLEND_PREMUL_OVER;
            clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_dst_over") == 0) {
            blend = BLEND_DST_OVER; clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_src_in") == 0) {
            blend = BLEND_SRC_IN;   clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_dst_in") == 0) {
            blend = BLEND_DST_IN;   clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_src_out") == 0) {
            blend = BLEND_SRC_OUT;  clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_dst_out") == 0) {
            blend = BLEND_DST_OUT;  clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_src_atop") == 0) {
            blend = BLEND_SRC_ATOP; clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_dst_atop") == 0) {
            blend = BLEND_DST_ATOP; clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strncmp(test_name, "bsweep_", 7) == 0) {
            blend = BLEND_XOR;      clear = (ClearColor){1e-8f, 0, 0, 0};
        } else if (strcmp(test_name, "blend_xor") == 0) {
            blend = BLEND_XOR;      clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_lighter") == 0) {
            blend = BLEND_LIGHTER;  clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_copy") == 0) {
            blend = BLEND_COPY;     clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_multiply") == 0) {
            blend = BLEND_MULTIPLY_PREMUL; clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "blend_const_tint") == 0) {
            blend = BLEND_CONSTANT_TINT;
            clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
            blend_k[0] = 0.3f; blend_k[1] = 0.7f; blend_k[2] = 0.5f; blend_k[3] = 1.0f;
            use_bc = 1;
        } else if (strcmp(test_name, "depth_test") == 0 ||
                   strcmp(test_name, "depth_d32") == 0) {
            ds_mode = DS_DEPTH_TEST;
        } else if (strcmp(test_name, "scissor") == 0) {
            sx = 53; sy = 71; sw = 137; sh = 113;
        } else if (strcmp(test_name, "logic_xor") == 0) {
            logic = LOGIC_XOR;
            clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "logic_invert") == 0) {
            logic = LOGIC_INVERT;
            clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
        } else if (strcmp(test_name, "color_mask_rgb") == 0) {
            clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
            color_mask = 0x7;
        } else if (strcmp(test_name, "color_mask_r") == 0) {
            clear = (ClearColor){0.4f, 0.6f, 0.2f, 1.0f};
            color_mask = 0x1;
        } else if (strcmp(test_name, "a2c") == 0) {
            clear = (ClearColor){0, 0, 0, 1};
        }
    }

    /* Set depth and stencil tests. */
    int sten_pass = STENCIL_OP_REPLACE;
    int sten_cmp = STENCIL_CMP_EQUAL;
    int sten_repeat = 1;
    int sten_ref = 1;
    int clear_sten = 0;
    int sten_cmp_mask = 0;
    int sten_write_mask = 0;
    int sten_back_pass = 0;
    int depth_cmp = -1;
    int sten_mask_count = 6;
    if (test_name) {
        if (strcmp(test_name, "stencil_incr") == 0) {
            sten_pass = STENCIL_OP_INCR_CLAMP;
            sten_repeat = 2;
            sten_ref = 2;
        } else if (strcmp(test_name, "stencil_decr") == 0) {
            sten_pass = STENCIL_OP_DECR_CLAMP;
            clear_sten = 5;
            sten_ref = 4;
        } else if (strcmp(test_name, "stencil_invert") == 0) {
            sten_pass = STENCIL_OP_INVERT;
            clear_sten = 0xff;
            sten_ref = 0;
        } else if (strcmp(test_name, "stencil_less") == 0) {
            sten_ref = 5; sten_cmp = STENCIL_CMP_LESS;
        } else if (strcmp(test_name, "stencil_greater") == 0) {
            clear_sten = 10; sten_ref = 2; sten_cmp = STENCIL_CMP_GREATER;
        } else if (strcmp(test_name, "stencil_notequal") == 0) {
            sten_ref = 1; sten_cmp = STENCIL_CMP_NOTEQUAL;
        } else if (strcmp(test_name, "stencil_twosided") == 0) {
            sten_pass = STENCIL_OP_INCR_CLAMP;
            sten_back_pass = STENCIL_OP_INCR_CLAMP + 1;
            sten_ref = 1; sten_cmp = STENCIL_CMP_EQUAL;
            sten_mask_count = 12;
        } else if (strcmp(test_name, "stencil_twosided_asym") == 0) {
            sten_pass = STENCIL_OP_INCR_CLAMP;
            sten_back_pass = STENCIL_OP_ZERO + 1;
            sten_ref = 1; sten_cmp = STENCIL_CMP_EQUAL;
            sten_mask_count = 12;
        } else if (strcmp(test_name, "stencil_incr_wrap") == 0) {
            sten_pass = STENCIL_OP_INCR_WRAP; sten_repeat = 2;
            clear_sten = 254; sten_ref = 0;
        } else if (strcmp(test_name, "stencil_decr_wrap") == 0) {
            sten_pass = STENCIL_OP_DECR_WRAP; sten_repeat = 2;
            clear_sten = 1; sten_ref = 255;
        } else if (strcmp(test_name, "stencil_zero") == 0) {
            sten_pass = STENCIL_OP_ZERO; clear_sten = 7;
            sten_ref = 7; sten_cmp = STENCIL_CMP_NOTEQUAL;
        } else if (strcmp(test_name, "stencil_keep") == 0) {
            sten_pass = STENCIL_OP_KEEP; clear_sten = 3; sten_ref = 3;
        } else if (strcmp(test_name, "stencil_leq") == 0) {
            sten_ref = 3; sten_cmp = STENCIL_CMP_LEQUAL;
        } else if (strcmp(test_name, "stencil_geq") == 0) {
            sten_ref = 3; sten_cmp = STENCIL_CMP_GEQUAL;
        } else if (strcmp(test_name, "stencil_never") == 0) {
            sten_ref = 1; sten_cmp = STENCIL_CMP_NEVER;
        } else if (strcmp(test_name, "stencil_wmask") == 0) {
            sten_ref = 0x53; sten_cmp = STENCIL_CMP_EQUAL;
            sten_write_mask = 0x0F;
            sten_cmp_mask = 0x0F;
        } else if (strcmp(test_name, "stencil_mask_lo4") == 0) {
            sten_ref = 0x53; sten_cmp = STENCIL_CMP_EQUAL;
            sten_cmp_mask = 0x0F;
        }
        else if (strcmp(test_name, "depth_lequal") == 0)   { ds_mode = DS_DEPTH_TEST; depth_cmp = 3; }
        else if (strcmp(test_name, "depth_greater") == 0)  { ds_mode = DS_DEPTH_TEST; depth_cmp = 4; }
        else if (strcmp(test_name, "depth_equal") == 0)    { ds_mode = DS_DEPTH_TEST; depth_cmp = 2; }
        else if (strcmp(test_name, "depth_geq") == 0)      { ds_mode = DS_DEPTH_TEST; depth_cmp = 6; }
        else if (strcmp(test_name, "depth_notequal") == 0) { ds_mode = DS_DEPTH_TEST; depth_cmp = 5; }
        else if (strcmp(test_name, "depth_always") == 0)   { ds_mode = DS_DEPTH_TEST; depth_cmp = 7; }
        else if (strcmp(test_name, "depth_never") == 0)    { ds_mode = DS_DEPTH_TEST; depth_cmp = 0; }
    }

    /* Set up Vulkan and the render settings. */
    VGPUContext ctx;
    vgpu_init(&ctx);

    if (getenv("VGPU_CFG_DBG"))
        fprintf(stderr, "CFG: blend=%d clear=%.3f,%.3f,%.3f,%.3f vs=%s fs=%s\n",
                blend, clear.r, clear.g, clear.b, clear.a, vert_spv, frag_spv);

    RenderConfig cfg = {
        .width = 256, .height = 256,
        .msaa = msaa, .format = format,
        .verts = verts, .vert_count = vert_count,
        .vert_spv = vert_spv, .frag_spv = frag_spv,
        .topology = topo,
        .line_width = line_w,
        .blend = blend,
        .logic = logic,
        .color_write_mask = color_mask,
        .clear = clear,
        .ds_mode = ds_mode,
        .clear_depth = 1.0f,
        .clear_stencil = clear_sten,
        .scissor_x = sx, .scissor_y = sy,
        .scissor_w = sw, .scissor_h = sh,
        .stencil_pass_op = sten_pass,
        .stencil_back_pass_op = sten_back_pass,
        .stencil_cmp_op = sten_cmp,
        .stencil_mask_repeat = sten_repeat,
        .stencil_compare_mask = sten_cmp_mask,
        .stencil_write_mask = sten_write_mask,
        .blend_constant = { blend_k[0], blend_k[1], blend_k[2], blend_k[3] },
        .use_blend_constant = use_bc,
        .alpha_to_coverage = test_name && strcmp(test_name, "a2c") == 0,
        .depth_compare_op = depth_cmp,
    };

    /* Set options for special draw tests. */
    static const uint16_t IDX_TRI[3]   = { 0, 1, 2 };
    static const uint16_t IDX_QUAD[6]  = { 0, 1, 2, 0, 2, 3 };
    if (test_name) {
        if (strcmp(test_name, "indexed_tri") == 0) {
            cfg.indices = IDX_TRI; cfg.index_count = 3;
        } else if (strcmp(test_name, "indexed_quad") == 0) {
            cfg.indices = IDX_QUAD; cfg.index_count = 6;
        }
    }

    if (test_name && strcmp(test_name, "load_split") == 0) {
        cfg.load_split = 6;
    }

    if (test_name && strcmp(test_name, "ubo") == 0) {
        cfg.use_ubo = 1;
    }

    if (test_name && strcmp(test_name, "depth_d32") == 0) {
        cfg.ds_d32 = 1;
    }

    if (test_name && strcmp(test_name, "instanced") == 0) {
        cfg.instance_count = 3;
    }
    if (test_name && strcmp(test_name, "indirect") == 0) {
        cfg.use_indirect = 1;
    }

    if (test_name && strcmp(test_name, "polygon_line") == 0) {
        cfg.polygon_line = 1;
    }

    if (test_name && strcmp(test_name, "vtx_fp16") == 0) {
        cfg.vtx_fp16 = 1;
    }

    if (test_name) {
        if (strcmp(test_name, "midpass_scissor") == 0) {
            cfg.midpass_split = 6;
        } else if (strcmp(test_name, "midpass_viewport") == 0) {
            cfg.midpass_split = 6;
            cfg.midpass_viewport = 1;
        } else if (strcmp(test_name, "midpass_both") == 0) {
            cfg.midpass_split = 6;
            cfg.midpass_viewport = 1;
            cfg.scissor_x = 64; cfg.scissor_y = 64;
            cfg.scissor_w = 128; cfg.scissor_h = 128;
        }
    }

    /* Set how to move, resize, or rotate the shapes. */
    if (test_name) {
        if (strcmp(test_name, "xform_identity") == 0) {
            cfg.vs_xform[0] = 1; cfg.vs_xform[4] = 1; cfg.vs_xform[8] = 1;
            cfg.use_xform = 1;
        } else if (strcmp(test_name, "xform_translate") == 0) {
            cfg.vs_xform[0] = 1; cfg.vs_xform[4] = 1; cfg.vs_xform[8] = 1;
            cfg.vs_xform[6] = 30; cfg.vs_xform[7] = 20;
            cfg.use_xform = 1;
        } else if (strcmp(test_name, "xform_scale") == 0) {
            cfg.vs_xform[0] = 0.5f; cfg.vs_xform[4] = 0.5f; cfg.vs_xform[8] = 1;
            cfg.use_xform = 1;
        } else if (strcmp(test_name, "xform_rotate") == 0) {
            float a = 30.0f * 3.14159265358979f / 180.0f;
            float c = cosf(a), s = sinf(a);
            cfg.vs_xform[0] = c;  cfg.vs_xform[1] = s;
            cfg.vs_xform[3] = -s; cfg.vs_xform[4] = c;
            cfg.vs_xform[8] = 1;
            cfg.vs_xform[6] = 128 - c*128 + s*128;
            cfg.vs_xform[7] = 128 - s*128 - c*128;
            cfg.use_xform = 1;
        }
    }
    /* Render the test and read back the pixels. */
    size_t size;
    void *pixels;
    if (is_texture_test) {
        const int TW = tex_size;
        const int TH = TW;
        TexFilter filt = (strcmp(test_name, "texture_linear") == 0 ||
                          strcmp(test_name, "blur_linear") == 0)
            ? TEX_FILTER_LINEAR : TEX_FILTER_NEAREST;
        TexAddr addr = TEX_ADDR_CLAMP_EDGE;
        if (test_name) {
            if      (strcmp(test_name, "wrap_repeat") == 0) addr = TEX_ADDR_REPEAT;
            else if (strcmp(test_name, "wrap_mirror") == 0) addr = TEX_ADDR_MIRROR;
            else if (strcmp(test_name, "wrap_border") == 0) addr = TEX_ADDR_CLAMP_BORDER;
        }
        if (is_r8) {
            if (!tex_file) {
                for (int y = 0; y < TH; y++)
                    for (int x = 0; x < TW; x++)
                        tex_r8_data[y*TW + x] = (uint8_t)(((x + y) * 255) / (TW + TH - 2));
            }
            cfg.tex_r8 = 1;
            pixels = render_test_textured_addr(&ctx, &cfg, tex_r8_data, TW, TH, filt, addr, &size);
        } else if (strcmp(test_name, "mip_nearest") == 0) {
            const int MW = 16, MH = 16;
            uint8_t mtex[16 * 16 * 4];
            make_test_texture(mtex, MW, MH);
            cfg.mip_levels = 5;
            pixels = render_test_textured_addr(&ctx, &cfg, mtex, MW, MH, filt, addr, &size);
        } else {
            if (!tex_file) make_test_texture(tex, TW, TH);
            pixels = render_test_textured_addr(&ctx, &cfg, tex, TW, TH, filt, addr, &size);
        }
    } else if (test_name && strcmp(test_name, "dst_read") == 0) {
        pixels = render_test_dst_read(&ctx, &cfg, &size);
    } else if (is_stencil_clip) {
        pixels = render_test_stencil_clip(&ctx, &cfg, sten_mask_count, sten_ref, &size);
    } else if (sample >= 0) {
        pixels = render_test_per_sample(&ctx, &cfg, sample, &size);
    } else {
        pixels = render_test(&ctx, &cfg, &size);
    }

    /* Save the pixels and free resources. */
    if (write_raw_file(out_path, pixels, size) != 0)
        die("failed to write %s", out_path);
    printf("Wrote %zu bytes to %s\n", size, out_path);

    free(pixels);
    vgpu_cleanup(&ctx);
    return 0;
}
