// Multiply tiny floats and subtract nearly equal ones.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    float x = uintBitsToFloat(uint(i+1)*127u);
    float n = uintBitsToFloat(0x00800000u + uint(i));
    precise float a = n - uintBitsToFloat(0x00800000u);
    color = vec4(x, x*16777216.0, n*0.5, a);
}
