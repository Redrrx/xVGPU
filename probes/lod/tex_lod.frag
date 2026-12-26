// Read the nearest texel at mip level 2.
#version 450

layout(set = 0, binding = 0) uniform sampler2D u_tex;

layout(location = 0) in vec2 frag_uv;
layout(location = 0) out vec4 color;

void main() {
    color = textureLod(u_tex, frag_uv, 2.0);
}
