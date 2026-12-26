// Vary the requested mip level from 2 to 3.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    float level=2.0+float(int(gl_FragCoord.y)*256+int(gl_FragCoord.x))/65536.0;
    color=vec4(textureLod(tex,uv,level).r,level,uv);
}
