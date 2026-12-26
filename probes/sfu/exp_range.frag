// Vary the inputs to exp2, log2, exp and pow.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    float x = (float(i)-32768.0)/512.0;
    float y = uintBitsToFloat((uint(p.y%254+1)<<23) | (uint(p.x)<<15));
    color = vec4(exp2(x), log2(y), exp(x), pow(1.5,x));
}
