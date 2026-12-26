// Discard pixels to the right of x = 160.
#version 450

layout(location = 0) in vec4 frag_color;
layout(location = 0) out vec4 color;

void main() {
    if (gl_FragCoord.x > 160.0) {
        discard;
    }
    color = frag_color;
}
