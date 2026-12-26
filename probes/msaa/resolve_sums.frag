// Split the same color total among samples in four ways.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; };
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    int n = int(samples);
    int sum = i % (255*n + 1);
    int s = gl_SampleID;
    int evenByte = sum/n + int(s < sum%n);
    int packedByte = clamp(sum - 255*s, 0, 255);
    int reversed = clamp(sum - 255*(n-1-s), 0, 255);
    int rotated = clamp(sum - 255*((s + i/(255*n+1))%n), 0, 255);
    color = vec4(evenByte, packedByte, reversed, rotated) / 255.0;
}
