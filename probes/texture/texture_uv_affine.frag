// Sample a rotated and stretched texture.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    vec2 v=mat2(1.37,-0.41,0.27,0.83)*(uv-0.5)+0.5;
    color=texture(tex,v);
}
