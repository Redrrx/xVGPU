// Measure mip blending in small steps between two levels.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    float g=(1.0+float(p.x+256*p.y)/65536.0)*8.0/64.0;
    vec2 gx=vec2(g,0),gy=vec2(0,1.0/64.0);
    color=vec4(textureGrad(tex,vec2(0.5),gx,gy).r,g,gy.y,1);
}
