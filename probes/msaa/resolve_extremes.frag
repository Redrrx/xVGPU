// Alternate high and low sample values before averaging.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    vec4 a=vec4(p.x,p.y,0,255);
    vec4 b=vec4(p.y,p.x,255,0);
    color=((gl_SampleID & 1)==0 ? a : b)/255.0;
}
