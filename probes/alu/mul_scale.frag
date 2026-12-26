// Multiply floats across a range of exponents.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float x=uintBitsToFloat((uint(p.y%254+1)<<23)|(uint(p.x)<<15));
    float y=uintBitsToFloat(0x3f000001u+uint(p.x)*32767u);
    color=vec4(x,y,x*y,y*x);
}
