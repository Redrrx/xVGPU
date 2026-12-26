// Read the lane ID and group size for each pixel.
#version 450
#extension GL_KHR_shader_subgroup_basic : require
layout(location=0) out vec4 result;
void main() {
    result=vec4(gl_SubgroupInvocationID,gl_SubgroupSize,gl_FragCoord.xy);
}
