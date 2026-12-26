// Divide a triangle using fractional even spacing.
#version 450
layout(triangles,fractional_even_spacing,ccw) in;
layout(location=0) patch in float level;
layout(location=0) out vec4 frag_color;
void main() {
    vec4 a=gl_in[0].gl_Position, b=gl_in[1].gl_Position, c=gl_in[2].gl_Position;
    vec2 q=gl_TessCoord.xy;
    gl_Position=a+q.x*(b-a)+q.y*(c-a);
    frag_color=vec4(q,level,1);
}
