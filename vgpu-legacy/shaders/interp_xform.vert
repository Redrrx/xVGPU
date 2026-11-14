#version 450

layout(location = 0) in vec2 pos;
layout(location = 1) in vec4 vert_color;

layout(location = 0) out vec4 frag_color;

/* Push constants: image size + fill color (24 bytes, matches base layout) +
 * 3x3 transform matrix stored as 3 vec4 (12 floats, 48 bytes). Total 72 bytes. */
layout(push_constant) uniform PC {
    vec2 size;
    vec4 fill;
    /* 3x3 matrix in column-major order, padded to vec4 for std430 alignment. */
    vec4 m0;  /* column 0: m[0][0], m[0][1], 0, 0 */
    vec4 m1;  /* column 1: m[1][0], m[1][1], 0, 0 */
    vec4 m2;  /* column 2 (translation): m[2][0], m[2][1], 0, 0 */
};

void main() {
    /* Apply affine 2D transform: p' = m * (p, 1).
     * If m0=(1,0,0,0), m1=(0,1,0,0), m2=(0,0,0,0) → identity. */
    vec2 tp = m0.xy * pos.x + m1.xy * pos.y + m2.xy;
    vec2 ndc = tp / (size * 0.5) - 1.0;
    gl_Position = vec4(ndc, 0.0, 1.0);
    gl_PointSize = 1.0;
    frag_color = vert_color;
}
