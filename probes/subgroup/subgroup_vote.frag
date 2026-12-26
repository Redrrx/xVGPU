// Read group votes on alternating columns.
#version 450
#extension GL_KHR_shader_subgroup_basic : require
#extension GL_KHR_shader_subgroup_vote : require
layout(location=0) out vec4 result;
void main() {
    bool v=(int(gl_FragCoord.x)&1)==0;
    result=vec4(float(subgroupAny(v)),float(subgroupAll(v)),float(subgroupAllEqual(v)),float(subgroupElect()));
}
