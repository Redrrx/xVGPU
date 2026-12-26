// Read FP32 sums, products and fused multiply-adds.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    float x=uintBitsToFloat((uint(page)<<16)|i);
    float y=0.5000000596046448;
    precise float a=x*y;
    precise float b=x+0.000000059604644775390625;
    result=vec4(x,a,b,fma(x,y,-x));
}
