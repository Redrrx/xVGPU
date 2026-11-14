#version 450

/* Full-range atan / atan2 sweep for RE'ing NV's Vulkan atan polynomial.
 * 65536 pixels -> idx 0..65535 -> t in [0,1]. Outputs raw fp32 to a
 * R32G32B32A32_SFLOAT target. Run on NV and Lavapipe, diff.
 *   R = atan(t)          z in [0,1]   (core branch, |z|<=1)
 *   G = atan(1 + 8t)     z in [1,9]   (reciprocal branch)
 *   B = atan(t, 1.0)     atan2(t,1) == atan(t)  (confirms 2-arg uses same core)
 *   A = atan(1.0, t)     atan2(1,t) = pi/2 - atan(t) for t>0  (quadrant) */

layout(location = 0) out vec4 color;

layout(push_constant) uniform PC {
    vec2 size;   /* pushed by harness (256,256); unused, kept for layout parity */
};

void main() {
    uint px  = uint(gl_FragCoord.x - 0.5);
    uint py  = uint(gl_FragCoord.y - 0.5);
    uint idx = py * 256u + px;                 /* 0..65535 */
    float t  = float(idx) / 65535.0;           /* [0,1] */

    vec4 o;
    o.r = atan(t);
    o.g = atan(1.0 + t * 8.0);
    o.b = atan(t, 1.0);
    o.a = atan(1.0, t);
    color = o;
}
