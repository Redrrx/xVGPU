// Increase the sample width past the last mip level.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    float t=(floor(gl_FragCoord.y)*256.0+floor(gl_FragCoord.x))/65536.0;
    float d=(60.0+16.0*t)/64.0;
    result=vec4(textureGrad(tex,uv,vec2(d,0),vec2(0,d)).r,d,uv);
}
