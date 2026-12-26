// Read the mip level chosen from changes in texture coordinates.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    vec2 p=floor(gl_FragCoord.xy);
    float dx=(1.0+floor(p.x/2.0)/2.0)/64.0;
    float dy=(1.0+floor(p.y/2.0)/2.0)/64.0;
    vec2 coord=0.25+mod(p,2.0)*vec2(dx,dy);
    color=vec4(texture(tex,coord).r,dx,dy,1);
}
