// Mirror texture coordinates at large powers of two.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    float scale=exp2(floor(uv.y*24.0));
    vec2 q=vec2(1.0*scale+uv.x,uv.y);
    result=vec4(texture(tex,q).rg,q);
}
