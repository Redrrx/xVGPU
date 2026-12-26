// Add the same three numbers in three orders.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float x=uintBitsToFloat(0x3f800000u+uint(i)*127u);
    float y=-1.0;
    float z=uintBitsToFloat(0x33800000u+uint(p.y)*32768u);
    color=vec4((x+y)+z,x+(y+z),(x+z)+y,x);
}
