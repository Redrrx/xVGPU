// Read the four red values around a sample point.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    ivec2 size=textureSize(tex,0);
    ivec2 p=ivec2(floor(uv*vec2(size)-0.5));
    ivec2 a=clamp(p,ivec2(0),size-1), b=clamp(p+1,ivec2(0),size-1);
    color=vec4(texelFetch(tex,a,0).r,texelFetch(tex,ivec2(b.x,a.y),0).r,
               texelFetch(tex,ivec2(a.x,b.y),0).r,texelFetch(tex,b,0).r);
}
