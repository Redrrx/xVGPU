// Rotate an 8x filter over one bright texel.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    vec2 axis=vec2(cos(uv.y*3.14159265),sin(uv.y*3.14159265));
    float distance=(uv.x-0.5)*32.0;
    float span=16.0;
    vec2 q=(vec2(32.5)+distance*axis)/64.0;
    vec2 dx=axis*span/64.0, dy=vec2(-axis.y,axis.x)/64.0;
    result=vec4(textureGrad(tex,q,dx,dy).r,distance,dx);
}
