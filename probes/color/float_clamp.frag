// Write colors below zero and above one.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float v=(float(i)-16384.0)/32768.0;
    color=vec4(v,-v,1.0-v,v*2.0);
}
