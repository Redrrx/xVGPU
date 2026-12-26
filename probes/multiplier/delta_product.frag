// Change one factor while holding the other fixed.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    float x=uintBitsToFloat(0x3f800000u+((uint(page)%128u)<<16)+i);
    float y=uintBitsToFloat(0x3faaaaabu);
    precise float t=x*y;
    result=vec4(x,y,t,fma(x,y,-t));
}
