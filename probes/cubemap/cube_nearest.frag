// Read the nearest texel on the selected cube face.
#version 450
layout(set=0,binding=0) uniform samplerCube tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    vec2 q=4.0*(uv-0.5);
    float z=uv.y<0.5 ? -1.0 : 1.0;
    result=texture(tex,vec3(q,z));
}
