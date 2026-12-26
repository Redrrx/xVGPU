// Read FP16 sums, products and fused multiply-adds.
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_float16 : require
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    uint h=i&65535u;
    float16_t x=float16_t(unpackHalf2x16(h).x);
    float16_t y=float16_t(0.50048828125);
    precise float16_t a=x*y;
    precise float16_t b=x+float16_t(0.00048828125);
    result=vec4(float(x),float(a),float(b),float(fma(x,y,-x)));
}
