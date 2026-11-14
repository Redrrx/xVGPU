#version 450

/* Sample an explicit mip level via textureLod. With VK_SAMPLER_MIPMAP_MODE_NEAREST
 * and an integer LOD this is NEAREST_MIPMAP_NEAREST selecting that level, then
 * NEAREST filtering within it. Skia uses mipmaps for drawImage downscale. */
layout(set = 0, binding = 0) uniform sampler2D u_tex;

layout(location = 0) in vec2 frag_uv;
layout(location = 0) out vec4 color;

void main() {
    color = textureLod(u_tex, frag_uv, 2.0);
}
