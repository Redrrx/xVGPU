// Rotate the sampling area and read the chosen mip blend.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    vec2 p=floor(gl_FragCoord.xy);
    float dx=(1.0+floor(p.x/2.0)/2.0)/64.0;
    float dy=(1.0+floor(p.y/2.0)/2.0)/64.0;
    color=vec4(textureGrad(tex,vec2(0.5),vec2(dx,dy),vec2(-dy,dx)).r,dx,dy,1);
}
