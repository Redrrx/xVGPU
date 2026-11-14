#version 450

/* 5x5 Gaussian blur via separable kernel: 25-tap weighted sample of the
 * bound texture. Tests texture sampling consistency under high tap count
 * (the precision profile that ctx.shadowBlur / CSS filter:blur exercise). */

layout(set = 0, binding = 0) uniform sampler2D u_tex;

layout(location = 0) in vec2 frag_uv;
layout(location = 0) out vec4 color;

void main() {
    /* Texel size for 8x8 reference texture. */
    vec2 dx = vec2(1.0 / 8.0, 0.0);
    vec2 dy = vec2(0.0, 1.0 / 8.0);

    /* Gaussian kernel weights (sigma ~1, normalized to sum=1 in 1D). */
    float k[5] = float[](0.0625, 0.25, 0.375, 0.25, 0.0625);

    vec4 sum = vec4(0.0);
    for (int i = -2; i <= 2; i++) {
        for (int j = -2; j <= 2; j++) {
            vec2 uv = frag_uv + float(i) * dx + float(j) * dy;
            sum += k[i + 2] * k[j + 2] * texture(u_tex, uv);
        }
    }
    color = sum;
}
