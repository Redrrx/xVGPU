#version 320 es
// Controlled fp16 (mediump) reduction-order probe. Same 16-weight sum computed
// three ways: R=forward chain, G=reverse chain, B=pairwise tree. Runtime values
// a[i] (depend on px) prevent constant-folding. Output raw to R32F target so the
// fp16 result is read verbatim. Run NV vs Lavapipe; if NV's R==G==B the compiler
// canonicalizes the order (and which numpy order it matches = NV's reduction);
// if R!=G!=B it preserves source order.
precision highp int;
precision mediump float;

layout(location = 0) out vec4 color;

void main() {
    int px = int(gl_FragCoord.x - 0.5);
    mediump float w[16] = float[16](
        0.004, 0.011, 0.027, 0.055, 0.094, 0.135, 0.165, 0.171,
        0.150, 0.111, 0.069, 0.036, 0.016, 0.006, 0.002, 0.0005);
    mediump float a[16];
    for (int i = 0; i < 16; i++) a[i] = float((px + i * 7) & 15);

    mediump float f = 0.0;
    for (int i = 0; i < 16; i++) f += w[i] * a[i];

    mediump float r = 0.0;
    for (int i = 15; i >= 0; i--) r += w[i] * a[i];

    mediump float t[16];
    for (int i = 0; i < 16; i++) t[i] = w[i] * a[i];
    for (int s = 8; s >= 1; s /= 2)
        for (int i = 0; i < s; i++) t[i] = t[2 * i] + t[2 * i + 1];

    color = vec4(f, r, t[0], 1.0);
}
