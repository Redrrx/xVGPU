// Convert integers to floats and back.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out uvec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    uint x=(uint(page)<<16)|i;
    float u=float(x);
    result=uvec4(x,floatBitsToUint(u),floatBitsToUint(float(int(x))),uint(min(u,4294967040.0)));
}
