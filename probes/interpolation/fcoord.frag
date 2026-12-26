// Write pixel coordinates to red and green.
#version 450

layout(location = 0) in vec4 frag_color;
layout(location = 0) out vec4 color;

void main() {
    color.r = gl_FragCoord.x;
    color.g = gl_FragCoord.y;
    color.b = 0.0;
    color.a = 1.0;
}
