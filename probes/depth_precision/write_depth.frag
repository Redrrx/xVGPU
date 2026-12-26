// Write consecutive float values to the depth buffer.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    uint i=uint(gl_FragCoord.x)+256u*uint(gl_FragCoord.y);
    uint first=page==0.0 ? 0x3eff8000u : ((uint(page)-1u)<<16);
    gl_FragDepth=uintBitsToFloat(first+i);
    result=vec4(1);
}
