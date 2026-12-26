// Vary alpha at all four positions in a 2 by 2 pixel block.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy)/2;
    float a = float(p.x + p.y*128)/16383.0;
    color = vec4(1,1,1,a);
}
