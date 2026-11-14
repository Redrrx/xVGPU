#version 450

/* Sample a single-channel R8_UNORM texture (glyph/coverage mask). Skia uses
 * R8 for text glyph masks. Output the coverage splatted to grayscale so the
 * sampled .r byte is directly visible for bit-exact comparison. */
layout(set = 0, binding = 0) uniform sampler2D u_tex;

layout(location = 0) in vec2 frag_uv;
layout(location = 0) out vec4 color;

void main() {
    float c = texture(u_tex, frag_uv).r;
    color = vec4(c, c, c, 1.0);
}
