// Read the IDs of the three neighboring lanes.
#version 450
#extension GL_KHR_shader_subgroup_basic : require
#extension GL_KHR_shader_subgroup_quad : require
layout(location=0) out vec4 result;
void main() {
    uint v=gl_SubgroupInvocationID;
    result=vec4(v,subgroupQuadSwapHorizontal(v),subgroupQuadSwapVertical(v),subgroupQuadSwapDiagonal(v));
}
