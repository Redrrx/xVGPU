#include "tests.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMG_SIZE 256

/* Helper: add one triangle (3 verts) to array, return new count */
static int tri(Vertex *v, int n,
               float x0, float y0, float x1, float y1, float x2, float y2,
               float r, float g, float b, float a) {
    v[n++] = (Vertex){ x0, y0, r, g, b, a };
    v[n++] = (Vertex){ x1, y1, r, g, b, a };
    v[n++] = (Vertex){ x2, y2, r, g, b, a };
    return n;
}

int test_edge_sweep(Vertex *verts) {
    int n = 0;
    /* 256 rows. Each row has a triangle whose right edge
       shifts by 1/256 pixel. Row 0 = 0/256 coverage,
       row 255 = 255/256 coverage of the rightmost pixel. */
    for (int row = 0; row < IMG_SIZE; row++) {
        float y_top = (float)row;
        float y_bot = (float)(row + 1);
        float x_left = 0.0f;
        /* Right edge: pixel 128 + fractional offset */
        float x_right = 128.0f + (float)row / (float)IMG_SIZE;

        n = tri(verts, n,
                x_left, y_top,
                x_right, y_top,
                x_right, y_bot,
                1, 1, 1, 1);
    }
    return n;
}

/* Helper: add a quad (2 triangles) as axis-aligned rect */
static int quad(Vertex *v, int n,
                float x, float y, float w, float h,
                float r, float g, float b, float a) {
    n = tri(v, n, x, y, x+w, y, x+w, y+h, r, g, b, a);
    n = tri(v, n, x, y, x+w, y+h, x, y+h, r, g, b, a);
    return n;
}

/* Helper: rotated quad centered at (cx,cy) */
static int rotated_quad(Vertex *v, int n,
                        float cx, float cy, float size, float angle_deg,
                        float r, float g, float b, float a) {
    float rad = angle_deg * 3.14159265f / 180.0f;
    float c = cosf(rad), s = sinf(rad);
    float hs = size * 0.5f;

    /* 4 corners of the quad, rotated */
    float px[4], py[4];
    float dx[4] = { -hs, hs, hs, -hs };
    float dy[4] = { -hs, -hs, hs, hs };
    for (int i = 0; i < 4; i++) {
        px[i] = cx + dx[i]*c - dy[i]*s;
        py[i] = cy + dx[i]*s + dy[i]*c;
    }

    /* Two triangles: 0-1-2 and 0-2-3 */
    n = tri(v, n, px[0],py[0], px[1],py[1], px[2],py[2], r,g,b,a);
    n = tri(v, n, px[0],py[0], px[2],py[2], px[3],py[3], r,g,b,a);
    return n;
}

int test_quads(Vertex *verts) {
    int n = 0;

    /* Axis-aligned quads at different sub-pixel offsets */
    n = quad(verts, n, 10.0f,   10.0f,  40, 40, 1, 0, 0, 1);
    n = quad(verts, n, 60.5f,   10.0f,  40, 40, 0, 1, 0, 1);
    n = quad(verts, n, 110.25f, 10.0f,  40, 40, 0, 0, 1, 1);
    n = quad(verts, n, 160.125f,10.0f,  40, 40, 1, 1, 1, 1);

    /* Rotated quads at various angles */
    n = rotated_quad(verts, n, 40,  120, 50, 15, 1, 0, 0, 1);
    n = rotated_quad(verts, n, 110, 120, 50, 30, 0, 1, 0, 1);
    n = rotated_quad(verts, n, 180, 120, 50, 45, 0, 0, 1, 1);
    n = rotated_quad(verts, n, 40,  200, 50, 60, 1, 1, 0, 1);

    /* Guard band test: large triangle extending way past viewport */
    n = tri(verts, n,
            -2048, 180,  2048, 180,  128, 250,
            1, 0, 1, 1);
    n = tri(verts, n,
            128, 160,  2048+500, -2048,  -2048-500, -2048,
            0, 1, 1, 1);

    return n;
}

int test_interp(Vertex *verts) {
    int n = 0;

    /* Large triangle: pure R at v0, pure G at v1, pure B at v2 */
    verts[n++] = (Vertex){ 128, 10,   1, 0, 0, 1 };
    verts[n++] = (Vertex){ 10,  240,  0, 1, 0, 1 };
    verts[n++] = (Vertex){ 246, 240,  0, 0, 1, 1 };

    /* Small triangles at sub-pixel offsets to stress barycentric precision */
    for (int i = 0; i < 8; i++) {
        float ox = 20.0f + i * 28.0f;
        float oy = 250.0f;
        float off = (float)i * 0.125f;
        verts[n++] = (Vertex){ ox + off,      oy,     1, 0.5f, 0, 1 };
        verts[n++] = (Vertex){ ox + 20 + off, oy,     0, 1, 0.5f, 1 };
        verts[n++] = (Vertex){ ox + 10 + off, oy - 15, 0.5f, 0, 1, 1 };
    }

    return n;
}

/* Triangle going OUTSIDE viewport — rasterizer must clip. Canvas2D
 * fillRect(-50, -50, 300, 300) hits this path. */
int test_clipped_tri(Vertex *verts) {
    int n = 0;
    /* Tri 1: vertex at (-50, -50) — fully clipped corner. */
    verts[n++] = (Vertex){ -50, -50,  1, 0, 0, 1 };
    verts[n++] = (Vertex){ 300, -50,  0, 1, 0, 1 };
    verts[n++] = (Vertex){ -50, 300,  0, 0, 1, 1 };
    /* Tri 2: spans the whole canvas, all 3 verts outside viewport. */
    verts[n++] = (Vertex){ -100, 128, 1, 1, 0, 1 };
    verts[n++] = (Vertex){  128, -100,1, 0, 1, 1 };
    verts[n++] = (Vertex){  400, 400, 0, 1, 1, 1 };
    return n;
}

/* Many sub-pixel triangles — stress small-triangle raster + curve approx
 * style geometry that Skia tessellates from paths. */
int test_subpixel_tris(Vertex *verts) {
    int n = 0;
    for (int j = 0; j < 16; j++) {
        for (int i = 0; i < 16; i++) {
            float cx = 16 + i * 14.0f, cy = 16 + j * 14.0f;
            float sz = 0.5f + 0.1f * ((i + j) & 3);  /* sub-pixel size */
            float r = (float)i / 15.0f, g = (float)j / 15.0f, b = 1.0f - r * g;
            verts[n++] = (Vertex){ cx,      cy,      r, g, b, 1 };
            verts[n++] = (Vertex){ cx + sz, cy,      r, g, b, 1 };
            verts[n++] = (Vertex){ cx,      cy + sz, r, g, b, 1 };
        }
    }
    return n;
}

/* Triangle strip: 4 vertices form 2 triangles sharing an edge.
 * Same coverage as 2 separate triangles via PRIM_TRIANGLE_LIST. */
int test_tri_strip(Vertex *verts) {
    /* Strip order: v0,v1,v2 forms tri-A, v1,v2,v3 forms tri-B sharing v1-v2 edge. */
    verts[0] = (Vertex){ 20, 30,    1, 0, 0, 1 };
    verts[1] = (Vertex){ 20, 220,   0, 1, 0, 1 };
    verts[2] = (Vertex){ 230, 30,   0, 0, 1, 1 };
    verts[3] = (Vertex){ 230, 220,  1, 1, 0, 1 };
    return 4;
}

/* Triangle fan: center + radial vertices. v0 is fan apex, all triangles share it. */
int test_tri_fan(Vertex *verts) {
    /* Fan: tri-i = (v0, v_i, v_(i+1)). 6 outer vertices = 5 triangles. */
    verts[0] = (Vertex){ 128, 128,  0.5f, 0.5f, 0.5f, 1 };  /* center */
    verts[1] = (Vertex){ 50,  50,   1, 0, 0, 1 };
    verts[2] = (Vertex){ 200, 50,   0, 1, 0, 1 };
    verts[3] = (Vertex){ 230, 200,  0, 0, 1, 1 };
    verts[4] = (Vertex){ 128, 246,  1, 1, 0, 1 };
    verts[5] = (Vertex){ 30,  200,  1, 0, 1, 1 };
    return 6;
}

/* Indexed triangle: same geometry as interp but with explicit indices.
 * Output should be IDENTICAL to test_interp result. */
int test_indexed_tri(Vertex *verts) {
    verts[0] = (Vertex){ 128, 10,   1, 0, 0, 1 };
    verts[1] = (Vertex){ 10,  240,  0, 1, 0, 1 };
    verts[2] = (Vertex){ 246, 240,  0, 0, 1, 1 };
    return 3;
}

/* Indexed quad: 4 unique vertices, 6 indices = 2 triangles sharing diagonal. */
int test_indexed_quad(Vertex *verts) {
    verts[0] = (Vertex){ 30,  30,   1, 0, 0, 1 };
    verts[1] = (Vertex){ 226, 30,   0, 1, 0, 1 };
    verts[2] = (Vertex){ 226, 226,  0, 0, 1, 1 };
    verts[3] = (Vertex){ 30,  226,  1, 1, 0, 1 };
    return 4;
}

/* Alpha-to-coverage exercise: large triangle with linearly varying alpha.
 * Vertex alpha goes 0.125 → 0.875 across the triangle so per-pixel alpha
 * after IPA spans the full A2C threshold range. */
int test_a2c(Vertex *verts) {
    int n = 0;
    verts[n++] = (Vertex){ 128, 10,   1, 0, 0, 0.125f };
    verts[n++] = (Vertex){ 10,  240,  0, 1, 0, 0.500f };
    verts[n++] = (Vertex){ 246, 240,  0, 0, 1, 0.875f };
    return n;
}

/* Single small triangle for instanced/indirect draw tests. The instanced
 * shader shifts each instance right by 60 px; 3 instances → 3 copies.
 * Flat color (all verts equal) so interpolation is constant — this isolates
 * the draw-submission mechanism from the fp32 IPA 1-ULP boundary effect. */
int test_one_tri(Vertex *verts) {
    verts[0] = (Vertex){ 20,  40,  0.25f, 0.5f, 0.75f, 1 };
    verts[1] = (Vertex){ 70,  40,  0.25f, 0.5f, 0.75f, 1 };
    verts[2] = (Vertex){ 45, 110,  0.25f, 0.5f, 0.75f, 1 };
    return 3;
}

/* Non-trivial vertex colors — FMA ordering matters here */
int test_interp2(Vertex *verts) {
    int n = 0;
    /* Same triangle, non-trivial colors where b*v produces real rounding */
    verts[n++] = (Vertex){ 128, 10,   0.3f, 0.7f, 0.15f, 1 };
    verts[n++] = (Vertex){ 10,  240,  0.85f, 0.2f, 0.55f, 1 };
    verts[n++] = (Vertex){ 246, 240,  0.1f, 0.95f, 0.4f, 1 };
    return n;
}

/* Barycentric probe: same large triangle, bary shader outputs gl_BaryCoordEXT */
int test_bary(Vertex *verts) {
    int n = 0;
    /* Same large triangle as interp test */
    verts[n++] = (Vertex){ 128, 10,   1, 0, 0, 1 };
    verts[n++] = (Vertex){ 10,  240,  0, 1, 0, 1 };
    verts[n++] = (Vertex){ 246, 240,  0, 0, 1, 1 };
    return n;
}

/* Line list: pairs of vertices form independent line segments.
 * Tests axis-aligned, 45°, and various sub-pixel-offset diagonals. */
int test_lines(Vertex *verts) {
    int n = 0;
    /* Horizontal at y=10..30 */
    verts[n++] = (Vertex){ 10,  10, 1, 0, 0, 1 };
    verts[n++] = (Vertex){ 246, 10, 1, 0, 0, 1 };
    verts[n++] = (Vertex){ 10,  20, 0, 1, 0, 1 };
    verts[n++] = (Vertex){ 246, 20, 0, 1, 0, 1 };
    /* Vertical at x=10..30 */
    verts[n++] = (Vertex){ 10, 40,  0, 0, 1, 1 };
    verts[n++] = (Vertex){ 10, 246, 0, 0, 1, 1 };
    verts[n++] = (Vertex){ 20, 40,  1, 1, 0, 1 };
    verts[n++] = (Vertex){ 20, 246, 1, 1, 0, 1 };
    /* 45 degree diagonals */
    verts[n++] = (Vertex){ 50,  50,  1, 0, 1, 1 };
    verts[n++] = (Vertex){ 200, 200, 1, 0, 1, 1 };
    verts[n++] = (Vertex){ 200, 50,  0, 1, 1, 1 };
    verts[n++] = (Vertex){ 50,  200, 0, 1, 1, 1 };
    /* Various angles */
    for (int i = 0; i < 8; i++) {
        float ang = (float)i * 11.25f * 3.14159265f / 180.0f;
        float cx = 128.0f, cy = 128.0f, r = 100.0f;
        verts[n++] = (Vertex){ cx, cy, 1, 1, 1, 1 };
        verts[n++] = (Vertex){ cx + r * cosf(ang), cy + r * sinf(ang), 1, 1, 1, 1 };
    }
    /* Sub-pixel offset starts */
    for (int i = 0; i < 8; i++) {
        float ox = 60.0f + i * 0.125f;
        verts[n++] = (Vertex){ ox,        220.0f, 0.5f, 0.5f, 0.5f, 1 };
        verts[n++] = (Vertex){ ox + 30.0f, 230.0f, 0.5f, 0.5f, 0.5f, 1 };
    }
    return n;
}

/* Line strip: connected segments. Stresses shared-vertex line setup. */
int test_line_strip(Vertex *verts) {
    int n = 0;
    /* Zigzag across the canvas */
    for (int i = 0; i < 16; i++) {
        float x = 16.0f + i * 14.5f;
        float y = (i % 2 == 0) ? 50.0f : 200.0f;
        verts[n++] = (Vertex){ x, y, (float)i / 16.0f, 1.0f - (float)i / 16.0f, 0.5f, 1 };
    }
    return n;
}

/* Point list: independent points at various sub-pixel offsets. */
int test_points(Vertex *verts) {
    int n = 0;
    /* Grid of points at integer positions */
    for (int j = 0; j < 8; j++) {
        for (int i = 0; i < 8; i++) {
            float x = 32.0f + i * 28.0f;
            float y = 32.0f + j * 28.0f;
            float r = (float)i / 7.0f;
            float g = (float)j / 7.0f;
            verts[n++] = (Vertex){ x, y, r, g, 1.0f - r * g, 1 };
        }
    }
    /* Sub-pixel offset row */
    for (int i = 0; i < 16; i++) {
        float x = 16.0f + i * 14.0f + i * 0.0625f;
        verts[n++] = (Vertex){ x, 240.0f, 1, 1, 0, 1 };
    }
    return n;
}

/* Blend test: a grid of full-screen-overlapping quads with varying alpha and
 * color, drawn in sequence with source-over blending against a non-trivial
 * clear color. Each row uses a different src color, each column a different
 * src alpha. The destination accumulates all draws — full blend chain test. */
int test_blend(Vertex *verts) {
    int n = 0;
    /* 8 columns x 6 rows of 32x32 quads at non-trivial sub-pixel offsets.
     * Each cell drawn twice, second draw uses a different alpha so the blend
     * recurrence is exercised. */
    static const float colors[6][3] = {
        {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f},
        {1.0f, 1.0f, 0.0f}, {1.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 1.0f},
    };
    for (int j = 0; j < 6; j++) {
        for (int i = 0; i < 8; i++) {
            float x = 16.0f + i * 28.5f + (j & 1) * 0.125f;
            float y = 16.0f + j * 38.5f + (i & 1) * 0.0625f;
            float r = colors[j][0], g = colors[j][1], b = colors[j][2];
            float a = 0.125f * (i + 1); /* 0.125, 0.25, 0.375, 0.5, ..., 1.0 */
            float w = 30.0f, h = 30.0f;
            /* 2 triangles per quad */
            verts[n++] = (Vertex){ x,   y,   r, g, b, a };
            verts[n++] = (Vertex){ x+w, y,   r, g, b, a };
            verts[n++] = (Vertex){ x+w, y+h, r, g, b, a };
            verts[n++] = (Vertex){ x,   y,   r, g, b, a };
            verts[n++] = (Vertex){ x+w, y+h, r, g, b, a };
            verts[n++] = (Vertex){ x,   y+h, r, g, b, a };
        }
    }
    return n;
}

/* Blend-rounding sweep (bsweep.frag): two fullscreen quads in one draw.
 * Quad 1 (color.r=0) writes the dst pattern through the XOR blend onto the
 * transparent-zero clear; quad 2 (color.r=1) XOR-blends the src pattern.
 * color.g selects the shader's slice (0=A, 0.5=C, 1=B). */
static int bsweep_quads(Vertex *v, float slice) {
    int n = 0;
    for (int q = 0; q < 2; q++) {
        float flag = (float)q;
        v[n++] = (Vertex){ 0,   0,   flag, slice, 0, 1 };
        v[n++] = (Vertex){ 256, 0,   flag, slice, 0, 1 };
        v[n++] = (Vertex){ 256, 256, flag, slice, 0, 1 };
        v[n++] = (Vertex){ 0,   0,   flag, slice, 0, 1 };
        v[n++] = (Vertex){ 256, 256, flag, slice, 0, 1 };
        v[n++] = (Vertex){ 0,   256, flag, slice, 0, 1 };
    }
    return n;
}
int test_bsweep_a(Vertex *v) { return bsweep_quads(v, 0.0f); }
int test_bsweep_b(Vertex *v) { return bsweep_quads(v, 1.0f); }
int test_bsweep_c(Vertex *v) { return bsweep_quads(v, 0.5f); }
int test_bsweep_d(Vertex *v) { return bsweep_quads(v, 0.25f); }
int test_bsweep_e(Vertex *v) { return bsweep_quads(v, 0.75f); }
int test_bsweep_f(Vertex *v) { return bsweep_quads(v, 0.4f); }

/* Tri-17 isolated (big guard-band tri 2 from test_quads) — for debugging
 * sample coverage at sub-fixed-point edge ties.
 *
 * Set VGPU_DELTA_X to shift V2.x by that amount (in pixels) — sweep this
 * value to find the exact threshold where NV and LV transition. */
int test_tri17(Vertex *v) {
    int n = 0;
    float dx = 0.0f;
    const char *e = getenv("VGPU_DELTA_X");
    if (e) dx = strtof(e, NULL);
    n = tri(v, n, 128, 160,
                  2048+500, -2048,
                  -2048-500 + dx, -2048,
           1, 0, 1, 1);
    return n;
}

/* Tri-8 isolated (rotated_quad first triangle from test_quads) */
int test_tri8(Vertex *v) {
    int n = 0;
    n = rotated_quad(v, n, 40, 120, 50, 15, 1, 0, 0, 1);
    /* rotated_quad emits 2 triangles; keep only first */
    return 3;
}

/* Stencil-clip mask geometry: first MASK_COUNT vertices form the mask shape
 * (a diamond polygon as 2 triangles), remaining vertices are the content
 * (colored triangles overlapping the mask region and outside it). The split
 * is communicated via the const MASK_COUNT below. */
#define STENCIL_CLIP_MASK_COUNT 6

int test_stencil_clip(Vertex *verts) {
    int n = 0;

    /* MASK: a diamond covering the central region. 2 triangles, 6 verts.
     * Color is irrelevant since color writes are disabled in pass 1. */
    verts[n++] = (Vertex){ 128,  48, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 208, 128, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128, 208, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128,  48, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128, 208, 0, 0, 0, 0 };
    verts[n++] = (Vertex){  48, 128, 0, 0, 0, 0 };

    /* CONTENT: a big colored triangle covering most of the canvas, masked by
     * the diamond. Vertex colors interpolated. */
    verts[n++] = (Vertex){ 128,  10, 1, 0, 0, 1 };
    verts[n++] = (Vertex){  10, 240, 0, 1, 0, 1 };
    verts[n++] = (Vertex){ 246, 240, 0, 0, 1, 1 };

    /* Second content triangle outside the mask — should be entirely culled. */
    verts[n++] = (Vertex){ 220, 220, 1, 1, 0, 1 };
    verts[n++] = (Vertex){ 250, 220, 1, 1, 0, 1 };
    verts[n++] = (Vertex){ 235, 250, 1, 1, 0, 1 };

    return n;
}

/* Stencil per-face test: 2 mask triangles, one CCW (front-facing) at left half,
 * one CW (back-facing) at right half. Front op INCR, back op INCR. Both halves
 * should get stencil=1 after mask. Content EQ ref=1 draws both halves. If a
 * backend mis-applies front op to back-faces or vice versa, halves diverge. */
int test_stencil_twosided(Vertex *verts) {
    int n = 0;
    /* MASK left half — CCW (front-facing in Vulkan default front=CCW). */
    verts[n++] = (Vertex){  40,  40, 0, 0, 0, 0 };
    verts[n++] = (Vertex){  40, 216, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128,  40, 0, 0, 0, 0 };  /* CCW: top-left, bot-left, top-mid */
    verts[n++] = (Vertex){ 128,  40, 0, 0, 0, 0 };
    verts[n++] = (Vertex){  40, 216, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128, 216, 0, 0, 0, 0 };
    /* MASK right half — CW (back-facing). Same coverage, reversed winding. */
    verts[n++] = (Vertex){ 128,  40, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 216,  40, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128, 216, 0, 0, 0, 0 };  /* CW */
    verts[n++] = (Vertex){ 216,  40, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 216, 216, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128, 216, 0, 0, 0, 0 };
    /* CONTENT — big colored triangle covering all. */
    verts[n++] = (Vertex){ 128,  10, 1, 0, 0, 1 };
    verts[n++] = (Vertex){  10, 240, 0, 1, 0, 1 };
    verts[n++] = (Vertex){ 246, 240, 0, 0, 1, 1 };
    return n;
}

/* Two triangles for dst-read test:
 *   Tri-1 (pass-1, normal write): big magenta covering left half.
 *   Tri-2 (pass-2, reads dst): big cyan covering right 75% — overlaps with
 *     tri-1 in central strip. In overlap area, output = src * dst. Outside
 *     overlap (right-only), output = src * clear (clear is non-trivial). */
int test_dst_read(Vertex *verts) {
    int n = 0;
    /* Pass-1: magenta on left half (CCW). */
    verts[n++] = (Vertex){   0,   0,  1.0f, 0.0f, 1.0f, 1 };
    verts[n++] = (Vertex){   0, 256,  1.0f, 0.0f, 1.0f, 1 };
    verts[n++] = (Vertex){ 192, 256,  1.0f, 0.0f, 1.0f, 1 };
    /* Pass-2: cyan covering right ~75% — reads dst from pass-1 in overlap. */
    verts[n++] = (Vertex){  64,   0,  0.0f, 1.0f, 1.0f, 1 };
    verts[n++] = (Vertex){  64, 256,  0.0f, 1.0f, 1.0f, 1 };
    verts[n++] = (Vertex){ 256, 256,  0.0f, 1.0f, 1.0f, 1 };
    return n;
}

/* Interpolation oracle: triangles from env VGPU_TRI, the probed varying in r.
 * Format: "x,y,val;x,y,val;x,y,val" per triangle, triangles joined by "|".
 * Example: VGPU_TRI="0,256,-1;0,127,128;61,256,-1"
 * Render with --format float and read channel 0 to see the interpolated
 * value each driver computes (the planescan oracle for setup arithmetic). */
int test_envtri(Vertex *verts) {
    const char *spec = getenv("VGPU_TRI");
    if (!spec) return 0;
    int n = 0;
    char buf[4096];
    strncpy(buf, spec, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = 0;
    for (char *tri_s = strtok(buf, "|"); tri_s && n + 3 <= 2040;
         tri_s = strtok(NULL, "|")) {
        float x[3], y[3], val[3];
        if (sscanf(tri_s, "%f,%f,%f;%f,%f,%f;%f,%f,%f",
                   &x[0], &y[0], &val[0], &x[1], &y[1], &val[1],
                   &x[2], &y[2], &val[2]) != 9)
            continue;
        for (int i = 0; i < 3; i++)
            verts[n++] = (Vertex){ x[i], y[i], val[i], 0, 0, 1 };
    }
    return n;
}

/* Lookup table: test name -> function */
TestFunc find_test(const char *name) {
    if (strcmp(name, "bsweep_a") == 0) return test_bsweep_a;
    if (strcmp(name, "bsweep_b") == 0) return test_bsweep_b;
    if (strcmp(name, "bsweep_c") == 0) return test_bsweep_c;
    if (strcmp(name, "bsweep_d") == 0) return test_bsweep_d;
    if (strcmp(name, "bsweep_e") == 0) return test_bsweep_e;
    if (strcmp(name, "bsweep_f") == 0) return test_bsweep_f;
    if (strcmp(name, "envtri") == 0) return test_envtri;
    if (strcmp(name, "dst_read") == 0) return test_dst_read;
    if (strcmp(name, "stencil_twosided") == 0) return test_stencil_twosided;
    if (strcmp(name, "edge_sweep") == 0) return test_edge_sweep;
    if (strcmp(name, "quads") == 0) return test_quads;
    if (strcmp(name, "interp") == 0) return test_interp;
    if (strcmp(name, "interp2") == 0) return test_interp2;
    if (strcmp(name, "bary") == 0) return test_bary;
    if (strcmp(name, "lines") == 0) return test_lines;
    if (strcmp(name, "lines_wide") == 0) return test_lines;
    if (strcmp(name, "lines_w5") == 0) return test_lines;
    if (strcmp(name, "line_strip") == 0) return test_line_strip;
    if (strcmp(name, "tri_strip") == 0) return test_tri_strip;
    if (strcmp(name, "tri_fan") == 0) return test_tri_fan;
    if (strcmp(name, "indexed_tri") == 0) return test_indexed_tri;
    if (strcmp(name, "indexed_quad") == 0) return test_indexed_quad;
    if (strcmp(name, "load_split") == 0) return test_quads;
    if (strcmp(name, "midpass_scissor") == 0) return test_quads;
    if (strcmp(name, "midpass_viewport") == 0) return test_quads;
    if (strcmp(name, "midpass_both") == 0) return test_quads;
    if (strcmp(name, "clipped_tri") == 0) return test_clipped_tri;
    if (strcmp(name, "subpixel_tris") == 0) return test_subpixel_tris;
    if (strcmp(name, "xform_identity") == 0) return test_interp;
    if (strcmp(name, "xform_translate") == 0) return test_interp;
    if (strcmp(name, "xform_scale") == 0) return test_interp;
    if (strcmp(name, "xform_rotate") == 0) return test_interp;
    if (strcmp(name, "points") == 0) return test_points;
    if (strcmp(name, "blend") == 0) return test_blend;
    if (strcmp(name, "blend_premul") == 0) return test_blend;
    if (strcmp(name, "blend_dst_over") == 0) return test_blend;
    if (strcmp(name, "blend_src_in") == 0) return test_blend;
    if (strcmp(name, "blend_dst_in") == 0) return test_blend;
    if (strcmp(name, "blend_src_out") == 0) return test_blend;
    if (strcmp(name, "blend_dst_out") == 0) return test_blend;
    if (strcmp(name, "blend_src_atop") == 0) return test_blend;
    if (strcmp(name, "blend_dst_atop") == 0) return test_blend;
    if (strcmp(name, "blend_xor") == 0) return test_blend;
    if (strcmp(name, "blend_lighter") == 0) return test_blend;
    if (strcmp(name, "blend_copy") == 0) return test_blend;
    if (strcmp(name, "blend_multiply") == 0) return test_blend;
    if (strcmp(name, "a2c") == 0) return test_a2c;
    if (strcmp(name, "stencil_clip") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_incr") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_decr") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_invert") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_incr_wrap") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_decr_wrap") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_zero") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_keep") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_less") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_greater") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_leq") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_geq") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_never") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_notequal") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_mask_lo4") == 0) return test_stencil_clip;
    if (strcmp(name, "stencil_twosided_asym") == 0) return test_stencil_twosided;
    if (strcmp(name, "stencil_wmask") == 0) return test_stencil_clip;
    if (strcmp(name, "blend_const_tint") == 0) return test_blend;
    if (strcmp(name, "discard") == 0) return test_interp;
    if (strcmp(name, "ubo") == 0) return test_interp;
    if (strcmp(name, "instanced") == 0) return test_one_tri;
    if (strcmp(name, "indirect") == 0) return test_interp;
    if (strcmp(name, "polygon_line") == 0) return test_one_tri;
    if (strcmp(name, "vtx_fp16") == 0) return test_one_tri;
    if (strcmp(name, "tri17") == 0) return test_tri17;
    if (strcmp(name, "tri8") == 0) return test_tri8;
    return NULL;
}
