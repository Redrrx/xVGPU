// Read four 16-bit depth comparisons at once.
#version 450
layout(set=0,binding=0) uniform sampler2DShadow tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    result=textureGather(tex,uv,floor(gl_FragCoord.y)/255.0);
}
