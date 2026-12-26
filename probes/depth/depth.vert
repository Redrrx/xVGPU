// Use the vertex alpha value as its depth.
#version 450
layout(location=0) in vec2 pos;
layout(location=1) in vec4 value;
layout(push_constant) uniform PC { vec2 size; };
layout(location=0) out vec4 tint;
void main() {
    gl_Position = vec4(pos*2.0/size - 1.0, value.a, 1);
    tint = vec4(value.rgb, 1);
}
