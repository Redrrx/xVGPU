// Write a different color at each sample before averaging.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    float k=float(gl_SampleID)/samples;
    vec2 v=gl_FragCoord.xy/256.0;
    result=vec4(v.x+k*.1,k,v.y-k*.1,1.0-k);
}
