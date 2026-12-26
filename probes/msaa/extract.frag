// Read one sample without averaging it with the others.
#version 450

layout(input_attachment_index = 0, set = 0, binding = 0) uniform subpassInputMS u_color;

layout(push_constant) uniform PC {
    int sample_index;
} pc;

layout(location = 0) out vec4 outColor;

void main() {
    outColor = subpassLoad(u_color, pc.sample_index);
}
