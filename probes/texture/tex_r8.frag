// Copy the red channel to all three color channels.
#version 450

layout(set = 0, binding = 0) uniform sampler2D u_tex;

layout(location = 0) in vec2 frag_uv;
layout(location = 0) out vec4 color;

void main() {
    float c = texture(u_tex, frag_uv).r;
    color = vec4(c, c, c, 1.0);
}
