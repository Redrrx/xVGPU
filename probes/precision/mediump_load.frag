// Read a medium-precision uniform into a full-precision output.
#version 450
precision mediump int;
precision highp float;
layout(location=0) in vec4 tint;
layout(binding=0) uniform Paint { vec2 size; mediump vec4 values; };
layout(location=0) out vec4 color;
void main() {
    color = values;
}
