// Shift each copy 60 pixels to the right.
#version 450

layout(location = 0) in vec2 pos;
layout(location = 1) in vec4 vert_color;

layout(location = 0) out vec4 frag_color;

layout(push_constant) uniform PC {
    vec2 size;
};

void main() {
    vec2 p = pos + vec2(float(gl_InstanceIndex) * 60.0, 0.0);
    vec2 ndc = p / (size * 0.5) - 1.0;
    gl_Position = vec4(ndc, 0.0, 1.0);
    gl_PointSize = 1.0;
    frag_color = vert_color;
}
