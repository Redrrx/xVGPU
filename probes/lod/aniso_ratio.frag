// Stretch the sampling area across a striped texture.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    float a=(1.0+floor(gl_FragCoord.y)/8.0)/64.0;
    color=textureGrad(tex,uv,vec2(a,0),vec2(0,1.0/64.0));
}
