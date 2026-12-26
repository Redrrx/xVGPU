// Read corner weights and the mask of covered samples.
#version 450
layout(location=0) centroid in vec4 weights;
layout(location=0) out vec4 color;
void main() {
    color=vec4(weights.xy,float(gl_SampleMaskIn[0]),1);
}
