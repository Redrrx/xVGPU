#version 450

/* Output gl_FragCoord.xy directly. Use to inspect what sub-pixel position
 * the rasterizer actually evaluated. With FLOAT MS attachment + per-sample
 * extract, we can compare LV's and NV's actual sample positions. */

layout(location = 0) in vec4 frag_color;  /* unused */
layout(location = 0) out vec4 color;

void main() {
    /* Output absolute coords scaled to fit fp32 range nicely. */
    color.r = gl_FragCoord.x;
    color.g = gl_FragCoord.y;
    color.b = 0.0;
    color.a = 1.0;
}
