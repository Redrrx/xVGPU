// Read the pixel coordinates of a neighboring lane.
#version 450
#extension GL_KHR_shader_subgroup_basic : require
#extension GL_KHR_shader_subgroup_shuffle : require
layout(location=0) out vec4 result;
void main() {
    uint partner=gl_SubgroupInvocationID^1u;
    result=vec4(subgroupShuffle(gl_FragCoord.xy,partner),gl_SubgroupInvocationID,partner);
}
