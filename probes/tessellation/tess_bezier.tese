// Place the generated points along a quadratic curve.
#version 450
layout(isolines,equal_spacing) in;
layout(location=0) patch in float level;
layout(location=0) out vec4 frag_color;
void main() {
    float t=gl_TessCoord.x;
    vec4 a=gl_in[0].gl_Position, b=gl_in[1].gl_Position, c=gl_in[2].gl_Position;
    gl_Position=mix(mix(a,b,t),mix(b,c,t),t);
    frag_color=vec4(t,gl_TessCoord.y,level,1);
}
