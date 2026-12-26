// Vary the exponent of each factor separately.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    float x=uintBitsToFloat((uint(p.x)<<23)|uint(page));
    float y=uintBitsToFloat((uint(p.y)<<23)|(uint(page)<<7));
    precise float t=x*y;
    result=vec4(x,y,t,fma(x,y,-t));
}
