// Compute a dot product with different precisions for each step.
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_float16 : require
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    float16_t a=float16_t(unpackHalf2x16((uint(page)+uint(p.x))&65535u).x);
    float16_t b=float16_t(unpackHalf2x16((0x3b00u+uint(page)+uint(p.y))&65535u).x);
    f16vec4 u=f16vec4(a,b,b,a), v=f16vec4(b,-a,a,b);
    precise f16vec4 t=u*v;
    result=vec4(float(dot(u,v)),dot(vec4(u),vec4(v)),dot(vec4(t),vec4(1)),float(a));
}
