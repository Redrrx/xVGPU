// Store values just below, at and above FP16 midpoints.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    uint h = uint(i % 31743);
    float a = unpackHalf2x16(h).x, b = unpackHalf2x16(h+1u).x;
    float mid = (a+b)*0.5;
    uint bits = floatBitsToUint(mid);
    color = vec4(uintBitsToFloat(bits-1u), mid, uintBitsToFloat(bits+1u), -mid);
}
