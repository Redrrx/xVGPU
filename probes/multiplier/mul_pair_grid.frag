// Vary both factors in small steps.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    uint j=(uint(page)<<16)|i;
    float x=uintBitsToFloat(0x3f800000u+(j&0xffffu)*127u);
    float y=uintBitsToFloat(0x3f800000u+(j>>16)*127u);
    precise float t=x*y;
    result=vec4(x,y,t,fma(x,y,-t));
}
