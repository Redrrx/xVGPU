// Pack normalized floats into signed and unsigned integers.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out uvec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    uint x=(uint(page)<<16)|i;
    uint y=(i*0x9e3779b9u)^0xffffffffu;
    vec4 values=vec4(float(p.x)-128.0,float(p.y)-128.0,float(p.x),float(p.y))/127.0;
    result=uvec4(packUnorm4x8(values),packSnorm4x8(values),packUnorm2x16(values.xy),packSnorm2x16(values.xy));
}
