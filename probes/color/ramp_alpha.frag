// Vary gray across columns and opacity down rows.
#version 450
layout(location=0) out vec4 color;
void main() {
    vec2 q=gl_FragCoord.xy/256.0;
    color=vec4(q.xxx,q.y);
}
