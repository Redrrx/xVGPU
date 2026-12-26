// Multiply FP16 inputs and add the products in FP32.
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_float16 : require
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    float16_t a=float16_t(unpackHalf2x16((uint(page)+uint(p.x))&65535u).x);
    float16_t b=float16_t(unpackHalf2x16((0x3b00u+uint(page)+uint(p.y))&65535u).x);
    float sum=0.0;
    for (int j=0;j<16;j++) sum=fma(float(a),float(b),sum);
    result=vec4(float(a),float(b),sum,float(float16_t(sum)));
}
