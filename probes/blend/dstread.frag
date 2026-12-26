// Multiply the new color by the existing pixel color.
#version 450

layout(location = 0) in vec4 frag_color;
layout(location = 0) out vec4 color;

layout(input_attachment_index = 0, set = 0, binding = 0) uniform subpassInput u_dst;

void main() {
    vec4 dst = subpassLoad(u_dst);
    vec4 src = frag_color;
    color.rgb = src.rgb * dst.rgb;
    color.a   = src.a + dst.a * (1.0 - src.a);
}
