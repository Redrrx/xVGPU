#version 450

/* Output gl_FragCoord per-sample as color. With sample-rate shading enabled
 * via gl_SampleID usage, this exposes the actual sub-pixel position used by
 * the rasterizer for each MSAA sample slot. */

layout(location = 0) out vec4 color;

void main() {
    int sid = gl_SampleID;
    /* gl_FragCoord.xy is sub-pixel position in framebuffer space.
     * Encode: x_frac = fract(gl_FragCoord.x), y_frac = fract(gl_FragCoord.y).
     * Both in [0, 1) — exactly the sample's sub-pixel offset within the pixel. */
    color.r = fract(gl_FragCoord.x);
    color.g = fract(gl_FragCoord.y);
    color.b = float(sid) / 8.0;
    color.a = 1.0;
}
