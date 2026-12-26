// Read whole-group and running sums.
#version 450
#extension GL_KHR_shader_subgroup_basic : require
#extension GL_KHR_shader_subgroup_arithmetic : require
layout(location=0) out vec4 result;
void main() {
    float x=gl_FragCoord.x;
    result=vec4(subgroupAdd(x),subgroupInclusiveAdd(x),subgroupExclusiveAdd(x),gl_SubgroupInvocationID);
}
