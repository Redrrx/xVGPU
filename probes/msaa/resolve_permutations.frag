// Rotate the same colors through the sample slots.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    int n=int(samples);
    int s=(gl_SampleID+p.y)%n;
    int a=(p.x+s*73)&255;
    int b=(p.x+(n-1-s)*73)&255;
    color=vec4(a,b,(s*73)&255,(n-1-s)*255/(n-1))/255.0;
}
