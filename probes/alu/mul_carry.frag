// Multiply values near a change in the exponent.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float x=uintBitsToFloat(0x3fb50000u+uint(i));
    float y=uintBitsToFloat(0x3fb504f3u);
    color=vec4(x,y,x*y,x*(-y));
}
