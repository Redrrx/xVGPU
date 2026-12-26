// Pass corner weights for each sample.
#version 450
layout(location=0) in vec2 pos;
layout(location=1) in vec4 value;
layout(push_constant) uniform PC { vec2 size; };
layout(location=0) sample out vec4 weights;
void main() {
    gl_Position = vec4(pos*2.0/size - 1.0, 0, 1);
    weights = value;
}
