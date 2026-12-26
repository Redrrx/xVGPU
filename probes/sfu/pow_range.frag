// Raise fractional bases to positive and negative powers.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float x=(float(p.x)+1.0)/128.0;
    float y=(float(p.y)-128.0)/16.0;
    color=vec4(x,y,pow(x,y),pow(x,-y));
}
