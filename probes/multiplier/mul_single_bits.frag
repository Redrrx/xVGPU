// Set individual bits in each factor before multiplying.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    float x=uintBitsToFloat(0x3f800000u|(1u<<(p.x%23))|(1u<<int(page)%23));
    float y=uintBitsToFloat(0x3f800000u|(1u<<(p.y%23)));
    precise float t=x*y;
    result=vec4(x,y,t,fma(x,y,-t));
}
