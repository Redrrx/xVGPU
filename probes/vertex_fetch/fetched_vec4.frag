// Write the vertex values directly to a floating-point pixel.
#version 450
layout(location=0) flat in vec4 data;
layout(location=0) out vec4 result;
void main() { result=data; }
