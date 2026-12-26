// Sample a stretched texture with 4x filtering.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    color = textureGrad(tex, uv, vec2(0.5, 0), vec2(0, 0.0625));
}
