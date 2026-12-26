// Rotate the sampling area across a striped texture.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    float a=gl_FragCoord.y*0.0122718463;
    vec2 d=vec2(cos(a),sin(a));
    color=textureGrad(tex,uv,d*0.25,vec2(-d.y,d.x)/64.0);
}
