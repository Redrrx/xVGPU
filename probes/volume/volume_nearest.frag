// Read the nearest texel in a stack of eight slices.
#version 450
layout(set=0,binding=0) uniform sampler3D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    float z=fract(uv.x*8.0+uv.y);
    result=texture(tex,vec3(uv,z));
}
