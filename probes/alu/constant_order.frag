// Move a small constant between terms in a sum.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float x=uintBitsToFloat(0x3f800000u+uint(i));
    float y=-uintBitsToFloat(0x3f800000u+uint(p.x));
    color=vec4((x+0.000000059604644775390625)+y,(x+y)+0.000000059604644775390625,x+(y+0.000000059604644775390625),x);
}
