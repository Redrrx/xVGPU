// Vary the low bits of both factors.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    uint a=uint(256*p.y+p.x);
    float x=uintBitsToFloat(0x3f800000u+(a&255u));
    float y=uintBitsToFloat(0x3fffffffu-(a>>8));
    color=vec4(x,y,x*y,y*x);
}
