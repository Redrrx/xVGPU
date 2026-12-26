// Read corner weights at each covered sample.
#version 450
layout(location=0) sample in vec4 weights;
layout(location=0) out vec4 color;
void main() {
    color = weights;
}
