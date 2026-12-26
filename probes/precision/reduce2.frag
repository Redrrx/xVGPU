#version 320 es
// Sum weighted values with and without fused operations.
precision highp int;
precision mediump float;

layout(location = 0) out vec4 color;

void main() {
    int px = int(gl_FragCoord.x - 0.5);
    int py = int(gl_FragCoord.y - 0.5);
    mediump float w[16] = float[16](
        0.004, 0.011, 0.027, 0.055, 0.094, 0.135, 0.165, 0.171,
        0.150, 0.111, 0.069, 0.036, 0.016, 0.006, 0.002, 0.0005);
    mediump float a[16];
    for (int i = 0; i < 16; i++)
        a[i] = float(((px + 1) * (i * 13 + 7) + py * 31) & 255) * (1.0 / 255.0);

    mediump float rf = 0.0;
    for (int i = 0; i < 16; i++) rf = fma(w[i], a[i], rf);

    precise mediump float gs = 0.0;
    for (int i = 0; i < 16; i++) {
        precise mediump float p = w[i] * a[i];
        gs = gs + p;
    }

    mediump float bc = 0.0;
    for (int i = 0; i < 16; i++) bc += w[i] * a[i];

    color = vec4(rf, gs, bc, 1.0);
}
