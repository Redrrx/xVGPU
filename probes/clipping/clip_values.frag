// Read corner values, depth and inverse W after clipping.
#version 450
layout(location=0) in vec4 varyingValue;
layout(location=0) out vec4 result;
void main() { result=vec4(varyingValue.xy,gl_FragCoord.z,gl_FragCoord.w); }
