// Add, multiply and divide using positive and negative zero.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float a=uintBitsToFloat(uint(p.x&1)<<31);
    float b=uintBitsToFloat(uint(p.y&1)<<31);
    color=vec4(a+b,a*b,1.0/a,atan(a,-1.0));
}
