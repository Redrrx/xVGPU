// Read the position and ID of each sample.
#version 450

layout(location = 0) out vec4 color;

void main() {
    color=vec4(gl_SamplePosition,float(gl_SampleID),1.0);
}
