// Read the carry from addition and the borrow from subtraction.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out uvec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    uint x=(uint(page)<<16)|i;
    uint y=(i*0x9e3779b9u)^0xffffffffu;
    uint carry,borrow; uint sum=uaddCarry(x,y,carry),diff=usubBorrow(x,y,borrow);
    result=uvec4(sum,carry,diff,borrow);
}
