// Read sine, cosine and tangent at increasingly large angles.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float x=uintBitsToFloat((uint(110+p.y%65)<<23)|(uint(p.x)<<15));
    color=vec4(x,sin(x),cos(x),tan(x));
}
