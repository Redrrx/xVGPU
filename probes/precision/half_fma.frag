// Subtract one from an FP16 product in one step or two.
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_float16 : require
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    float16_t a = float16_t(1.0+float(p.x)/1024.0);
    float16_t b = float16_t(1.0-float(p.y)/1024.0);
    precise float16_t product = a*b;
    precise float16_t separate = product - float16_t(1);
    color = vec4(float(fma(a,b,float16_t(-1))),float(separate),float(a*b-float16_t(1)),float(product));
}
