// Store values near the smallest normal FP16 number.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float v=uintBitsToFloat(0x387f8000u+uint(i));
    color=vec4(v,-v,v*0.5,2.0*v);
}
