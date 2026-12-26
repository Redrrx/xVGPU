// Give each sample a different color before blending.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 color;
void main() {
    float v=(float(gl_SampleID)+0.5)/samples;
    color=vec4(v,1.0-v,floor(gl_FragCoord.y)/255.0,floor(gl_FragCoord.x)/255.0);
}
