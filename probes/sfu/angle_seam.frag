// Read angles on both sides of the negative X axis.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    vec2 d=gl_FragCoord.xy-vec2(128.5);
    color=vec4(d,atan(d.y,d.x),length(d));
}
