// Divide by 7 using a literal, a uniform and a reciprocal.
#version 450
layout(push_constant) uniform PC { vec2 size; };
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    float x = uintBitsToFloat(0x3f800000u + uint(i)*127u);
    float divisor = size.x - 249.0;
    color = vec4(x/7.0, x*(1.0/7.0), x/divisor, x);
}
