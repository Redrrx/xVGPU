// Read each mip level generated from a 64 by 64 texture.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int level=(p.x/64+4*(p.y/64))%7;
    ivec2 dim=textureSize(tex,level);
    color=texelFetch(tex,(p%64)%dim,level);
}
