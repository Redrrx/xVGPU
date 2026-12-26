// Set texture coordinates inside and outside the image.
static int texture_quad(Vertex *v) {
    int n = quad(v, 0, 0, 0, 256, 256, 0, 0, 0, 1);
    for (int i = 0; i < n; i++) {
        v[i].r = v[i].x / 256;
        v[i].g = v[i].y / 256;
    }
    return n;
}

static int wrap(Vertex *v) {
    int n = texture_quad(v);
    for (int i = 0; i < n; i++) {
        v[i].r = 3*v[i].r - 1;
        v[i].g = 3*v[i].g - 1;
    }
    return n;
}
