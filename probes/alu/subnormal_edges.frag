// Halve and double values near the smallest normal float.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float a=uintBitsToFloat(0x007f8000u+uint(i));
    color=vec4(a,a*0.5,a*2.0,-a);
}
