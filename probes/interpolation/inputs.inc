// Set triangle positions and corner values.
static int test_interp(Vertex *verts) {
    int n = 0;

    verts[n++] = (Vertex){ 128, 10,   1, 0, 0, 1 };
    verts[n++] = (Vertex){ 10,  240,  0, 1, 0, 1 };
    verts[n++] = (Vertex){ 246, 240,  0, 0, 1, 1 };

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

static int test_clipped_tri(Vertex *verts) {
    int n = 0;
    verts[n++] = (Vertex){ -50, -50,  1, 0, 0, 1 };
    verts[n++] = (Vertex){ 300, -50,  0, 1, 0, 1 };
    verts[n++] = (Vertex){ -50, 300,  0, 0, 1, 1 };
    verts[n++] = (Vertex){ -100, 128, 1, 1, 0, 1 };
    verts[n++] = (Vertex){  128, -100,1, 0, 1, 1 };
    verts[n++] = (Vertex){  400, 400, 0, 1, 1, 1 };
    return n;
}

static int test_interp2(Vertex *verts) {
    int n = 0;
    verts[n++] = (Vertex){ 128, 10,   0.3f, 0.7f, 0.15f, 1 };
    verts[n++] = (Vertex){ 10,  240,  0.85f, 0.2f, 0.55f, 1 };
    verts[n++] = (Vertex){ 246, 240,  0.1f, 0.95f, 0.4f, 1 };
    return n;
}

static int test_bary(Vertex *verts) {
    int n = 0;
    verts[n++] = (Vertex){ 128, 10,   1, 0, 0, 1 };
    verts[n++] = (Vertex){ 10,  240,  0, 1, 0, 1 };
    verts[n++] = (Vertex){ 246, 240,  0, 0, 1, 1 };
    return n;
}

static int test_envtri(Vertex *verts) {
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

static int interpolation_phase(Vertex *v) {
    const float phase=probe_page/65536.0f;
    v[0]=(Vertex){.125f+phase,.375f,0,1,-1,1};
    v[1]=(Vertex){245.25f+phase,14.5f,1,-1,1,1};
    v[2]=(Vertex){10.5f+phase,247.75f,-1,0,.25f,1};
    return 3;
}

static int w_sweep(Vertex *v) {
    int n=test_bary(v);
    v[0].a=1.0f;
    v[1].a=1.0f+probe_page/65536.0f;
    v[2].a=.25f+(65535-probe_page)/262144.0f;
    return n;
}
