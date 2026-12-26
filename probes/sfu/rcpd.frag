// Read the reciprocals of positive and negative floats.
#version 450
layout(location=0) out vec4 color;
void main() {
    uvec2 p=uvec2(gl_FragCoord.xy);
    float x=uintBitsToFloat(0x3f800000u+((256u*p.y+p.x)<<7));
    color=vec4(x,1.0/x,-x,1.0/(-x));
}
