// Read exponential values near integer inputs.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float x=float(p.y-128)+float(p.x-128)/65536.0;
    color=vec4(x,exp2(x),exp(x),exp2(-x));
}
