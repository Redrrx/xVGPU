// Take reciprocals just above and below powers of two.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    float x=uintBitsToFloat((uint(1+p.y%254)<<23)+uint(p.x)-128u);
    float r=1.0/x;
    result=vec4(x,r,1.0/(-x),fma(r,x,-1.0));
}
