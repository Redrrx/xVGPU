// Add, multiply and take square roots of infinities and NaNs.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float a=uintBitsToFloat(0x7f800000u|(uint(i&1)<<31)|uint(i>>1));
    color=vec4(a,a+1.0,a*0.0,sqrt(a));
}
