// Read unsigned integers as floats, one vertex per pixel.
#version 450
layout(location=0) in uvec4 attr;
layout(location=0) flat out vec4 data;
void main() {
    ivec2 ij=ivec2(gl_VertexIndex%256,gl_VertexIndex/256);
    gl_Position=vec4((vec2(ij)+0.5)/128.0-1.0,0,1);
    gl_PointSize=1.0;
    data=vec4(attr);
}
