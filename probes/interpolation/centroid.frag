// Read corner weights on partly covered pixels.
#version 450
layout(location=0) centroid in vec4 weights;
layout(location=0) out vec4 color;
void main() {
    color = weights;
}
