// Pass corner weights for centroid sampling.
#version 450
layout(location=0) in vec2 pos;
layout(location=1) in vec4 value;
layout(push_constant) uniform PC { vec2 size; };
layout(location=0) centroid out vec4 weights;
void main() {
    gl_Position = vec4(pos*2.0/size - 1.0, 0, 1);
    weights = value;
}
