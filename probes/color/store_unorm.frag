// Convert a float ramp and values near 12-bit steps to bytes.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    float v = float(i >> 4)/4096.0;
    uint bits = floatBitsToUint(v);
    color = vec4(float(i)/65535.0, uintBitsToFloat(max(bits,1u)-1u),
                 uintBitsToFloat(bits+1u), (float((i>>4)%255)+0.5)/255.0);
}
