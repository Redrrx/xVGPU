// Draw overlapping triangles with different opacities.
static int test_a2c(Vertex *verts) {
    int n = 0;
    verts[n++] = (Vertex){ 128, 10,   1, 0, 0, 0.125f };
    verts[n++] = (Vertex){ 10,  240,  0, 1, 0, 0.500f };
    verts[n++] = (Vertex){ 246, 240,  0, 0, 1, 0.875f };
    return n;
}

static int translucent_edges(Vertex *v) {
    int n=tri(v,0,8,12,247,240,25,192,.87f,.13f,.25f,1);
    return tri(v,n,235,7,37,229,230,193,.15f,.37f,.93f,.6f);
}
