// Compare the reference depth to the nearest 32-bit depth value.
#version 450
layout(set=0,binding=0) uniform sampler2DShadow tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    float z=floor(gl_FragCoord.x)/255.0;
    vec2 q=vec2(uv.y,fract(uv.x*16.0));
    result=vec4(texture(tex,vec3(q,z)),z,q);
}
