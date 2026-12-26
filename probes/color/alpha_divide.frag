// Divide color by nonzero alpha.
#version 450
layout(location=0) out vec4 color;
void main() {
    vec2 v=floor(gl_FragCoord.xy)/255.0;
    float a=max(v.y,1.0/255.0);
    color=vec4(v.x,a,v.x/a,(1.0-v.x)/a);
}
