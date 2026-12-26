// Pass each patch position and segment count to the GPU.
#version 450
layout(location=0) in vec2 pos;
layout(location=1) in vec4 value;
layout(location=0) out float frequency;
void main() {
    gl_Position=vec4(pos/128.0-1.0,0,1);
    frequency=value.x;
}
