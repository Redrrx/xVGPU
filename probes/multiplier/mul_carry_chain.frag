// Vary the number of trailing one bits in a factor.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    uint mask=(1u<<(p.y%24))-1u;
    float x=uintBitsToFloat(0x3f800000u|mask);
    float y=uintBitsToFloat((0x3f800000u+uint(p.x)+uint(page)*256u)|((uint(p.y)&1u)<<31));
    precise float t=x*y;
    result=vec4(x,y,t,fma(x,y,-t));
}
