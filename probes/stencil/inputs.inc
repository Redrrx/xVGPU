// Build the shapes used to write and read stencil masks.
static int test_stencil_clip(Vertex *verts) {
    int n = 0;

    verts[n++] = (Vertex){ 128,  48, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 208, 128, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128, 208, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128,  48, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128, 208, 0, 0, 0, 0 };
    verts[n++] = (Vertex){  48, 128, 0, 0, 0, 0 };

    verts[n++] = (Vertex){ 128,  10, 1, 0, 0, 1 };
    verts[n++] = (Vertex){  10, 240, 0, 1, 0, 1 };
    verts[n++] = (Vertex){ 246, 240, 0, 0, 1, 1 };

    verts[n++] = (Vertex){ 220, 220, 1, 1, 0, 1 };
    verts[n++] = (Vertex){ 250, 220, 1, 1, 0, 1 };
    verts[n++] = (Vertex){ 235, 250, 1, 1, 0, 1 };

    return n;
}

static int test_stencil_twosided(Vertex *verts) {
    int n = 0;
    verts[n++] = (Vertex){  40,  40, 0, 0, 0, 0 };
    verts[n++] = (Vertex){  40, 216, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128,  40, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128,  40, 0, 0, 0, 0 };
    verts[n++] = (Vertex){  40, 216, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128, 216, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128,  40, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 216,  40, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128, 216, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 216,  40, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 216, 216, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128, 216, 0, 0, 0, 0 };
    verts[n++] = (Vertex){ 128,  10, 1, 0, 0, 1 };
    verts[n++] = (Vertex){  10, 240, 0, 1, 0, 1 };
    verts[n++] = (Vertex){ 246, 240, 0, 0, 1, 1 };
    return n;
}
