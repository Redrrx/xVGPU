#version 450

/* Scalar (uniform / non-divergent) SFU repro. Every transcendental input
 * derives from the push constant only, so llvmpipe's divergence analysis
 * emits the ops on its SCALAR data path — the case that broke the
 * VGPU_MATCH SFU-table codegen (invalid extractelement on a scalar i32;
 * originally hit by Chromium WebGL shaders calling acos(uniform)). */

layout(location = 0) out vec4 color;

layout(push_constant) uniform PC {
    vec2 size;   /* pushed by harness (256,256) */
};

void main() {
    float u = size.x / 256.0;              /* uniform-derived, == 1.0 */
    float s = sqrt(u + 1.0);               /* scalar fsqrt  -> sqrt tables */
    float r = inversesqrt(u + 2.0);        /* scalar frsq   -> rsqrt tables */
    float c = 1.0 / (u + 3.0);             /* scalar frcp   -> rcp table */
    float a = acos(u * 0.25);              /* the WebGL trigger shape */
    color = vec4(s, r, c, a);
}
