// Read four filtered samples before adding them.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    vec2 d=vec2(1.0/float(textureSize(tex,0).x),0);
    color=vec4(texture(tex,uv-d*1.5).r,texture(tex,uv-d*0.5).r,texture(tex,uv+d*0.5).r,texture(tex,uv+d*1.5).r);
}
