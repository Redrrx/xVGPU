// Build triangles with varying depth, perspective and overlap.
static int depth_slope(Vertex *v) {
    float d=(1+probe_page)/131072.0f;
    v[0]=(Vertex){0,0,.125f,1,0,1};
    v[1]=(Vertex){256,0,.625f+d*.5f,1,0,1};
    v[2]=(Vertex){0,256,.375f+d,1,0,1};
    return 3;
}
static int depth_perspective(Vertex *v) {
    depth_slope(v);
    v[1].g=2; v[2].g=4;
    return 3;
}
static int depth_overlap(Vertex *v) {
    depth_slope(v);
    v[3]=(Vertex){0,0,.75f,1,0,1};
    v[4]=(Vertex){256,0,.25f,1,0,1};
    v[5]=(Vertex){0,256,.125f,1,0,1};
    return 6;
}

static int depth_stencil_overlap(Vertex *v) {
    depth_slope(v);
    v[3]=(Vertex){32,32,.5f,1,0,1};
    v[4]=(Vertex){224,32,.5f,1,0,1};
    v[5]=(Vertex){32,224,.5f,1,0,1};
    return 6;
}
