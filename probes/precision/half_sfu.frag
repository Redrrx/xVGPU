// Read FP16 reciprocals, inverse roots, powers and logarithms.
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_float16 : require
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    float16_t x = float16_t(float(i+1)/8192.0);
    color = vec4(float(float16_t(1)/x),float(inversesqrt(x)),float(exp2(x)),float(log2(x)));
}
