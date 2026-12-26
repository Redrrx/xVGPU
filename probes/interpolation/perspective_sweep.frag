// Read the three corner weights and inverse W.
#version 450
layout(location=0) in vec4 v;
layout(location=0) out vec4 result;
void main() { result=vec4(v.rgb,gl_FragCoord.w); }
