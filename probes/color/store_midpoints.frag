// Write colors halfway between byte values and just to either side.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    float t=(float(min(p.x,254))+0.5)/255.0;
    uint u=floatBitsToUint(t);
    color=vec4(uintBitsToFloat(u-1u),t,uintBitsToFloat(u+1u),uintBitsToFloat(u+uint(p.y)-128u));
}
