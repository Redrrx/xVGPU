// Read edge distance and coverage at two precisions.
#version 450
precision mediump int;
precision highp float;
layout(location=0) out vec4 color;
void main() {
    vec2 p = (gl_FragCoord.xy - vec2(128.13,127.72)) / 128.0;
    mediump vec2 q = p;
    mediump float d = sqrt(dot(q,q));
    float ref = length(p);
    color = vec4(d, ref, clamp(96.5-128.0*d,0.0,1.0), clamp(96.5-128.0*ref,0.0,1.0));
}
