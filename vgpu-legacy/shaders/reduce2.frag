#version 320 es
// fp16 MAC pattern probe: isolate FUSED (1 round/tap) vs SEPARATE (2 rounds/tap)
// forward chains, NO tree-reorder confound. Mimics the Skia blur accumulation,
// which the NIR shows as separate fp16 fmul+fadd (round-trip blocks ffma fusion).
// Inputs a[i] are FRACTIONAL fp16 (like bilinear texture samples), not integers.
// R = fused forward  (sum = fma(w,a,sum))
// G = separate forward (p=w*a rounded, then sum=sum+p rounded) via `precise`
// B = compiler's choice (sum += w*a)
// If NV's G != LV's G -> the per-op fp16 MAC diverges = the blur bug.
// If fusing (R) matches NV but separate (G) doesn't -> NV fuses (HFMA2).
precision highp int;
precision mediump float;

layout(location = 0) out vec4 color;

void main() {
    int px = int(gl_FragCoord.x - 0.5);
    int py = int(gl_FragCoord.y - 0.5);
    mediump float w[16] = float[16](
        0.004, 0.011, 0.027, 0.055, 0.094, 0.135, 0.165, 0.171,
        0.150, 0.111, 0.069, 0.036, 0.016, 0.006, 0.002, 0.0005);
    // fractional fp16 inputs mimicking texture samples in [0,1)
    mediump float a[16];
    for (int i = 0; i < 16; i++)
        a[i] = float(((px + 1) * (i * 13 + 7) + py * 31) & 255) * (1.0 / 255.0);

    // R: fused forward chain (single rounding per tap)
    mediump float rf = 0.0;
    for (int i = 0; i < 16; i++) rf = fma(w[i], a[i], rf);

    // G: separate forward chain (two roundings per tap, no reorder)
    precise mediump float gs = 0.0;
    for (int i = 0; i < 16; i++) {
        precise mediump float p = w[i] * a[i];
        gs = gs + p;
    }

    // B: compiler's choice
    mediump float bc = 0.0;
    for (int i = 0; i < 16; i++) bc += w[i] * a[i];

    color = vec4(rf, gs, bc, 1.0);
}
