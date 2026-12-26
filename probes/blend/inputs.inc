// Draw overlapping shapes with different colors and opacities.
static int test_blend(Vertex *verts) {
    int n = 0;
    static const float colors[6][3] = {
        {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f},
        {1.0f, 1.0f, 0.0f}, {1.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 1.0f},
    };
    for (int j = 0; j < 6; j++) {
        for (int i = 0; i < 8; i++) {
            float x = 16.0f + i * 28.5f + (j & 1) * 0.125f;
            float y = 16.0f + j * 38.5f + (i & 1) * 0.0625f;
            float r = colors[j][0], g = colors[j][1], b = colors[j][2];
            float a = 0.125f * (i + 1);
            float w = 30.0f, h = 30.0f;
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
static int test_bsweep_a(Vertex *v) { return bsweep_quads(v, 0.0f); }
static int test_bsweep_b(Vertex *v) { return bsweep_quads(v, 1.0f); }
static int test_bsweep_c(Vertex *v) { return bsweep_quads(v, 0.5f); }
static int test_bsweep_d(Vertex *v) { return bsweep_quads(v, 0.25f); }
static int test_bsweep_e(Vertex *v) { return bsweep_quads(v, 0.75f); }
static int test_bsweep_f(Vertex *v) { return bsweep_quads(v, 0.4f); }

static int test_dst_read(Vertex *verts) {
    int n = 0;
    verts[n++] = (Vertex){   0,   0,  1.0f, 0.0f, 1.0f, 1 };
    verts[n++] = (Vertex){   0, 256,  1.0f, 0.0f, 1.0f, 1 };
    verts[n++] = (Vertex){ 192, 256,  1.0f, 0.0f, 1.0f, 1 };
    verts[n++] = (Vertex){  64,   0,  0.0f, 1.0f, 1.0f, 1 };
    verts[n++] = (Vertex){  64, 256,  0.0f, 1.0f, 1.0f, 1 };
    verts[n++] = (Vertex){ 256, 256,  0.0f, 1.0f, 1.0f, 1 };
    return n;
}

static int blend_layers(Vertex *v) {
    int n=0;
    for (int i=0;i<256;i++) n=quad(v,n,i,0,256-i,256,.015625f,.00390625f,.03125f,.03125f);
    return n;
}
