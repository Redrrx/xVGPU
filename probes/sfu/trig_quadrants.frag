// Sample sine, cosine and tangent near multiples of 90 degrees.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float t=float(p.y+1)*1.5707963267948966;
    float x=uintBitsToFloat(floatBitsToUint(t)+uint(p.x)-128u);
    color=vec4(x,sin(x),cos(x),tan(x));
}
