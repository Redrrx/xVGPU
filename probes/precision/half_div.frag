// Divide FP16 inputs directly and through a reciprocal.
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_float16 : require
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    float16_t a = float16_t((float(p.x)+1.0)/128.0);
    float16_t b = float16_t((float(p.y)+3.0)/256.0);
    precise float16_t r = float16_t(1)/b;
    color = vec4(float(a/b),float(a*r),float(a)/float(b),float(r));
}
