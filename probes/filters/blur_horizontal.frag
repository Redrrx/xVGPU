// Read four samples along a horizontal line.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    vec2 delta=vec2(1.0,0.0)/vec2(textureSize(tex,0));
    result=vec4(texture(tex,uv-2.0*delta).r,texture(tex,uv-delta).r,texture(tex,uv+delta).r,texture(tex,uv+2.0*delta).r);
}
