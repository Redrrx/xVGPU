// Read one bit for each active lane.
#version 450
#extension GL_KHR_shader_subgroup_basic : require
#extension GL_KHR_shader_subgroup_ballot : require
layout(location=0) out uvec4 result;
void main() {
    result=subgroupBallot(true);
}
