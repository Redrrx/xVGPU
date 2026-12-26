// Divide a line using fractional even spacing.
#version 450
layout(isolines,fractional_even_spacing) in;
layout(location=0) patch in float level;
layout(location=0) out vec4 frag_color;
void main() {
    float t=gl_TessCoord.x;
    vec4 a=gl_in[0].gl_Position, b=gl_in[1].gl_Position, c=gl_in[2].gl_Position;
    gl_Position=mix(a,b,t)+0.5*(c-a);
    frag_color=vec4(t,gl_TessCoord.y,level,1);
}
