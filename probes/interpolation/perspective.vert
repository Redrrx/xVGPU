// Vary W without moving the triangle on screen.
#version 450
layout(location=0) in vec2 pos;
layout(location=1) in vec4 value;
layout(push_constant) uniform PC { vec2 size; };
layout(location=0) out float perspectiveValue;
layout(location=1) noperspective out float affineValue;
void main() {
    float w = float(1 << (gl_VertexIndex % 3));
    gl_Position = vec4((pos*2.0/size - 1.0)*w, 0, w);
    perspectiveValue = affineValue = value.g;
}
