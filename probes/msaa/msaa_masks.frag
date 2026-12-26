// Set a different sample mask in each column.
#version 450
layout(location=0) out vec4 color;
void main() {
    gl_SampleMask[0]=int(gl_FragCoord.x);
    color=vec4(1);
}
