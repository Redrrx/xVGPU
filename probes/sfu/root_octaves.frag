// Read roots and reciprocals for inputs from 1 to just below 4.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float x=uintBitsToFloat(0x3f800000u+(uint(i)<<8));
    color=vec4(x,sqrt(x),inversesqrt(x),1.0/x);
}
