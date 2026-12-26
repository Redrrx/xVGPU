// Build vertices for indexed and repeated draws.
static int test_indexed_tri(Vertex *verts) {
    verts[0] = (Vertex){ 128, 10,   1, 0, 0, 1 };
    verts[1] = (Vertex){ 10,  240,  0, 1, 0, 1 };
    verts[2] = (Vertex){ 246, 240,  0, 0, 1, 1 };
    return 3;
}

static int test_indexed_quad(Vertex *verts) {
    verts[0] = (Vertex){ 30,  30,   1, 0, 0, 1 };
    verts[1] = (Vertex){ 226, 30,   0, 1, 0, 1 };
    verts[2] = (Vertex){ 226, 226,  0, 0, 1, 1 };
    verts[3] = (Vertex){ 30,  226,  1, 1, 0, 1 };
    return 4;
}

static int test_one_tri(Vertex *verts) {
    verts[0] = (Vertex){ 20,  40,  0.25f, 0.5f, 0.75f, 1 };
    verts[1] = (Vertex){ 70,  40,  0.25f, 0.5f, 0.75f, 1 };
    verts[2] = (Vertex){ 45, 110,  0.25f, 0.5f, 0.75f, 1 };
    return 3;
}

static const uint16_t indices[] = {0,1,2,0,2,3};
