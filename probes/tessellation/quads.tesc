// Set the segment count for all sides of a quad.
#version 450
layout(vertices=3) out;
layout(location=0) in float frequency[];
layout(location=0) patch out float level;
void main() {
    gl_out[gl_InvocationID].gl_Position=gl_in[gl_InvocationID].gl_Position;
    if (gl_InvocationID==0) {
        level=frequency[0];
        gl_TessLevelOuter[0]=level; gl_TessLevelOuter[1]=level; gl_TessLevelOuter[2]=level;
        gl_TessLevelInner[0]=level;
        gl_TessLevelOuter[3]=level; gl_TessLevelInner[1]=level;
    }
}
