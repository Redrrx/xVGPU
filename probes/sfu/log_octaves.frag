// Read logarithms across a range of exponents.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float x=uintBitsToFloat((uint(p.y%254+1)<<23)|(uint(p.x)<<15));
    color=vec4(x,log2(x),log(x),sqrt(x));
}
