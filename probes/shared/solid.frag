// Fill covered pixels with one color.
#version 450

layout(location = 0) out vec4 color;

layout(push_constant) uniform PC {
    vec2 size;
    vec4 fill_color;
};

void main() {
    color = fill_color;
}
