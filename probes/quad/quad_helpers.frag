// Identify which neighbors ran only to supply derivatives.
#version 450
#extension GL_KHR_shader_subgroup_basic : require
#extension GL_KHR_shader_subgroup_quad : require
layout(location=0) out vec4 result;
void main() {
    uint h=uint(gl_HelperInvocation);
    result=vec4(subgroupQuadBroadcast(h,0),subgroupQuadBroadcast(h,1),subgroupQuadBroadcast(h,2),subgroupQuadBroadcast(h,3));
}
