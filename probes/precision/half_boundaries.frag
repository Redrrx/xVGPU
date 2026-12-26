// Round values near FP16 midpoints and limits.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    uint h = uint(i % 31744);
    float a = unpackHalf2x16(h).x;
    float b = h == 31743u ? 65536.0 : unpackHalf2x16(h+1u).x;
    float mid = (a+b)*0.5;
    uint bits = floatBitsToUint(mid);
    uint lo = packHalf2x16(vec2(uintBitsToFloat(bits-1u), mid));
    uint hi = packHalf2x16(vec2(uintBitsToFloat(bits+1u), -mid));
    color = vec4(unpackHalf2x16(lo), unpackHalf2x16(hi));
}
