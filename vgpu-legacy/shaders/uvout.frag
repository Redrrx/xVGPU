#version 450
/* Output the interpolated texture coordinate (frag_uv) directly, to measure the
 * sampler-input uv precision (LV vs NV) independent of the bilinear filter. */
layout(location = 0) in vec2 frag_uv;
layout(location = 0) out vec4 color;
void main() {
    color = vec4(frag_uv, 0.0, 1.0);
}
