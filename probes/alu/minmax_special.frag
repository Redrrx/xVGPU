// Swap the inputs to min and max with NaNs and signed zeros.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float a=uintBitsToFloat(((i&2)!=0?0x7fc00000u:0u)|uint(i>>2)|uint(i&1)<<31);
    float b=(i&4)!=0 ? (float(p.y)-128.0)/128.0 : uintBitsToFloat(uint(p.y&1)<<31);
    color=vec4(min(a,b),min(b,a),max(a,b),max(b,a));
}
