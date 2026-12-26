// Convert pixel positions to clip coordinates.
#version 450

layout(location = 0) in vec2 pos;

layout(push_constant) uniform PC {
    vec2 size;
};

void main() {
    vec2 ndc = pos / (size * 0.5) - 1.0;
    gl_Position = vec4(ndc, 0.0, 1.0);
}
