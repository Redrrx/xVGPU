// Place the generated points along a circular arc.
#version 450
layout(isolines,equal_spacing) in;
layout(location=0) patch in float level;
layout(location=0) out vec4 frag_color;
void main() {
    float t=gl_TessCoord.x;
    vec4 a=gl_in[0].gl_Position, b=gl_in[1].gl_Position, c=gl_in[2].gl_Position;
    gl_Position=a+0.5*(b-a)*(1.0+cos(t*6.2831853))+0.5*(c-a)*(1.0+sin(t*6.2831853));
    frag_color=vec4(t,gl_TessCoord.y,level,1);
}
