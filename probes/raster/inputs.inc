// Place shapes at whole and fractional pixel positions.
static int test_edge_sweep(Vertex *verts) {
    int n = 0;
    for (int row = 0; row < IMG_SIZE; row++) {
        float y_top = (float)row;
        float y_bot = (float)(row + 1);
        float x_left = 0.0f;
        float x_right = 128.0f + (float)row / (float)IMG_SIZE;

        n = tri(verts, n,
                x_left, y_top,
                x_right, y_top,
                x_right, y_bot,
                1, 1, 1, 1);
    }
    return n;
}

static int test_quads(Vertex *verts) {
    int n = 0;

    n = quad(verts, n, 10.0f,   10.0f,  40, 40, 1, 0, 0, 1);
    n = quad(verts, n, 60.5f,   10.0f,  40, 40, 0, 1, 0, 1);
    n = quad(verts, n, 110.25f, 10.0f,  40, 40, 0, 0, 1, 1);
    n = quad(verts, n, 160.125f,10.0f,  40, 40, 1, 1, 1, 1);

    n = rotated_quad(verts, n, 40,  120, 50, 15, 1, 0, 0, 1);
    n = rotated_quad(verts, n, 110, 120, 50, 30, 0, 1, 0, 1);
    n = rotated_quad(verts, n, 180, 120, 50, 45, 0, 0, 1, 1);
    n = rotated_quad(verts, n, 40,  200, 50, 60, 1, 1, 0, 1);

    n = tri(verts, n,
            -2048, 180,  2048, 180,  128, 250,
            1, 0, 1, 1);
    n = tri(verts, n,
            128, 160,  2048+500, -2048,  -2048-500, -2048,
            0, 1, 1, 1);

    return n;
}

static int test_subpixel_tris(Vertex *verts) {
    int n = 0;
    for (int j = 0; j < 16; j++) {
        for (int i = 0; i < 16; i++) {
            float cx=16+i*14.0f+i/32.0f, cy=16+j*14.0f+j/32.0f;
            float sz=0.625f;
            float r = (float)i / 15.0f, g = (float)j / 15.0f, b = 1.0f - r * g;
            verts[n++] = (Vertex){ cx,      cy,      r, g, b, 1 };
            verts[n++] = (Vertex){ cx + sz, cy,      r, g, b, 1 };
            verts[n++] = (Vertex){ cx,      cy + sz, r, g, b, 1 };
        }
    }
    return n;
}

static int test_tri_strip(Vertex *verts) {
    verts[0] = (Vertex){ 20, 30,    1, 0, 0, 1 };
    verts[1] = (Vertex){ 20, 220,   0, 1, 0, 1 };
    verts[2] = (Vertex){ 230, 30,   0, 0, 1, 1 };
    verts[3] = (Vertex){ 230, 220,  1, 1, 0, 1 };
    return 4;
}

static int test_tri_fan(Vertex *verts) {
    verts[0] = (Vertex){ 128, 128,  0.5f, 0.5f, 0.5f, 1 };
    verts[1] = (Vertex){ 50,  50,   1, 0, 0, 1 };
    verts[2] = (Vertex){ 200, 50,   0, 1, 0, 1 };
    verts[3] = (Vertex){ 230, 200,  0, 0, 1, 1 };
    verts[4] = (Vertex){ 128, 246,  1, 1, 0, 1 };
    verts[5] = (Vertex){ 30,  200,  1, 0, 1, 1 };
    return 6;
}

static int test_lines(Vertex *verts) {
    int n = 0;
    verts[n++] = (Vertex){ 10,  10, 1, 0, 0, 1 };
    verts[n++] = (Vertex){ 246, 10, 1, 0, 0, 1 };
    verts[n++] = (Vertex){ 10,  20, 0, 1, 0, 1 };
    verts[n++] = (Vertex){ 246, 20, 0, 1, 0, 1 };
    verts[n++] = (Vertex){ 10, 40,  0, 0, 1, 1 };
    verts[n++] = (Vertex){ 10, 246, 0, 0, 1, 1 };
    verts[n++] = (Vertex){ 20, 40,  1, 1, 0, 1 };
    verts[n++] = (Vertex){ 20, 246, 1, 1, 0, 1 };
    verts[n++] = (Vertex){ 50,  50,  1, 0, 1, 1 };
    verts[n++] = (Vertex){ 200, 200, 1, 0, 1, 1 };
    verts[n++] = (Vertex){ 200, 50,  0, 1, 1, 1 };
    verts[n++] = (Vertex){ 50,  200, 0, 1, 1, 1 };
    for (int i = 0; i < 8; i++) {
        float ang = (float)i * 11.25f * 3.14159265f / 180.0f;
        float cx = 128.0f, cy = 128.0f, r = 100.0f;
        verts[n++] = (Vertex){ cx, cy, 1, 1, 1, 1 };
        verts[n++] = (Vertex){ cx + r * cosf(ang), cy + r * sinf(ang), 1, 1, 1, 1 };
    }
    for (int i = 0; i < 8; i++) {
        float ox = 60.0f + i * 0.125f;
        verts[n++] = (Vertex){ ox,        220.0f, 0.5f, 0.5f, 0.5f, 1 };
        verts[n++] = (Vertex){ ox + 30.0f, 230.0f, 0.5f, 0.5f, 0.5f, 1 };
    }
    return n;
}

static int test_line_strip(Vertex *verts) {
    int n = 0;
    for (int i = 0; i < 16; i++) {
        float x = 16.0f + i * 14.5f;
        float y = (i % 2 == 0) ? 50.0f : 200.0f;
        verts[n++] = (Vertex){ x, y, (float)i / 16.0f, 1.0f - (float)i / 16.0f, 0.5f, 1 };
    }
    return n;
}

static int test_points(Vertex *verts) {
    int n = 0;
    for (int j = 0; j < 8; j++) {
        for (int i = 0; i < 8; i++) {
            float x = 32.0f + i * 28.0f;
            float y = 32.0f + j * 28.0f;
            float r = (float)i / 7.0f;
            float g = (float)j / 7.0f;
            verts[n++] = (Vertex){ x, y, r, g, 1.0f - r * g, 1 };
        }
    }
    for (int i = 0; i < 16; i++) {
        float x = 16.0f + i * 14.0f + i * 0.0625f;
        verts[n++] = (Vertex){ x, 240.0f, 1, 1, 0, 1 };
    }
    return n;
}

static int test_tri17(Vertex *v) {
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

static int test_tri8(Vertex *v) {
    int n = 0;
    n = rotated_quad(v, n, 40, 120, 50, 15, 1, 0, 0, 1);
    return 3;
}

static int guard_band(Vertex *v) {
    return tri(v,0,-2048,-1301,2421,1723,-53,276,1,1,1,1);
}

static int shared_edges(Vertex *v) {
    int n=0;
    for (int j=0;j<16;j++) for (int i=0;i<16;i++) {
        float x=16*i+i/16.0f, y=16*j+j/16.0f;
        n=tri(v,n,x,y,x+14,y,x+14,y+14,1,0,0,1);
        n=tri(v,n,x,y,x+14,y+14,x,y+14,0,1,0,1);
    }
    return n;
}

static int edge_angles(Vertex *v) {
    int n=0;
    for (int i=0;i<256;i++) {
        float x=16*(i%16)+1, y=16*(i/16)+1;
        float t=i/256.0f;
        n=tri(v,n,x,y,x+14,y+14*t,x+14*(1-t),y+14,1,1,1,1);
    }
    return n;
}
