// Round the product and the sum to FP16.
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_float16 : require
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    float16_t a=float16_t(unpackHalf2x16((uint(page)+uint(p.x))&65535u).x);
    float16_t b=float16_t(unpackHalf2x16((0x3b00u+uint(page)+uint(p.y))&65535u).x);
    float x=float(a),y=float(b);
    float16_t mid=float16_t(x*y);
    result=vec4(x,y,float(mid),float(float16_t(float(mid)+y)));
}
