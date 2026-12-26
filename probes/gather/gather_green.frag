// Read the green channel of four neighboring texels.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    result=textureGather(tex,uv,1);
}
