// Read four texels at an offset of (-2, 1).
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    result=textureGatherOffset(tex,uv,ivec2(-2,1),0);
}
