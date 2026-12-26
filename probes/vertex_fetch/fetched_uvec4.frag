// Write the vertex bits directly to an integer pixel.
#version 450
layout(location=0) flat in uvec4 data;
layout(location=0) out uvec4 result;
void main() { result=data; }
