// Store a linear color ramp as sRGB.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float t=float(i)/65535.0;
    color=vec4(t,1.0-t,0.5,t);
}
