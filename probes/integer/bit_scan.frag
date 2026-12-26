// Find the first and last set bits, count them and reverse the bits.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out uvec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    uint x=(uint(page)<<16)|i;
    uint y=(i*0x9e3779b9u)^0xffffffffu;
    result=uvec4(findLSB(x),findMSB(x),bitCount(x),bitfieldReverse(x));
}
