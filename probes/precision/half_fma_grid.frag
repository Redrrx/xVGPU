// Multiply each FP16 input and subtract one in a single step.
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_float16 : require
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    float16_t a=float16_t(unpackHalf2x16(i).x);
    float16_t b=float16_t(unpackHalf2x16((uint(page)+0x3c00u)&65535u).x);
    float16_t v=fma(a,b,float16_t(-1));
    result=vec4(float(a),float(b),float(v),float(i));
}
