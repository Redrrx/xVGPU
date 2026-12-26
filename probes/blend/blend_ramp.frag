// Vary color across columns and opacity down rows.
#version 450
layout(location=0) out vec4 color;
void main() {
    vec2 v=floor(gl_FragCoord.xy)/255.0;
    color=vec4(v.x,1.0-v.x,v.y,v.y);
}
