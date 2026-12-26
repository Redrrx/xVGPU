// Read FP16 square roots and inverse square roots.
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_float16 : require
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    float16_t x = float16_t(unpackHalf2x16(uint(i%31743+1)).x);
    precise float16_t r = inversesqrt(x);
    color = vec4(float(sqrt(x)),float(float16_t(1)/r),sqrt(float(x)),float(x));
}
