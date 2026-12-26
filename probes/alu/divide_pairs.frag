// Divide each pair of floats in both directions.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float a=uintBitsToFloat(0x3f800000u+uint(p.x)*32767u);
    float b=uintBitsToFloat(0x3f800000u+uint(p.y)*32767u);
    color=vec4(a,b,a/b,b/a);
}
