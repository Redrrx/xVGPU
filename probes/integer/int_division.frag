// Read the quotient and remainder of unsigned division.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out uvec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    uint x=(uint(page)<<16)|i;
    uint y=(i*0x9e3779b9u)^0xffffffffu;
    uint divisor=(y&65535u)+1u;
    result=uvec4(x,divisor,x/divisor,x%divisor);
}
