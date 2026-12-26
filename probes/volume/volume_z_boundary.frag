// Move between slices while keeping X and Y fixed.
#version 450
layout(set=0,binding=0) uniform sampler3D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    float z=(floor(gl_FragCoord.y)*256.0+floor(gl_FragCoord.x))/65536.0;
    result=vec4(texture(tex,vec3(0.5,0.5,z)).rgb,z);
}
