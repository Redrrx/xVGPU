#version 450

/* Manual bilinear via 4 NEAREST texelFetch calls + explicit weighted sum.
 * Used to determine NV's exact bilinear formula by comparison against
 * sampler-LINEAR reference. */

layout(set = 0, binding = 0) uniform sampler2D u_tex;

layout(location = 0) in vec2 frag_uv;
layout(location = 0) out vec4 color;

void main() {
    /* For 8x8 texture: tex coords in [0, 8] */
    ivec2 sz = textureSize(u_tex, 0);
    vec2 t = frag_uv * vec2(sz) - 0.5;
    ivec2 i0 = ivec2(floor(t));
    vec2 f = t - vec2(i0);
    ivec2 i1 = i0 + 1;

    /* Clamp to edge */
    i0 = clamp(i0, ivec2(0), sz - 1);
    i1 = clamp(i1, ivec2(0), sz - 1);

    vec4 v00 = texelFetch(u_tex, ivec2(i0.x, i0.y), 0);
    vec4 v01 = texelFetch(u_tex, ivec2(i1.x, i0.y), 0);
    vec4 v10 = texelFetch(u_tex, ivec2(i0.x, i1.y), 0);
    vec4 v11 = texelFetch(u_tex, ivec2(i1.x, i1.y), 0);

    /* 4-tap weighted sum (single FMA chain, single rounding per add) */
    vec4 w = vec4((1.0 - f.x) * (1.0 - f.y),
                  f.x * (1.0 - f.y),
                  (1.0 - f.x) * f.y,
                  f.x * f.y);
    color = w.x * v00 + w.y * v01 + w.z * v10 + w.w * v11;
}
