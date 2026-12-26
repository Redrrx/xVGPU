// Read asin, acos and atan from minus one to nearly one.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float x=float(i)/32768.0-1.0;
    color=vec4(x,asin(x),acos(x),atan(x));
}
