// Sample between texels in a 37 by 37 image.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    color=texture(tex,uv);
}
