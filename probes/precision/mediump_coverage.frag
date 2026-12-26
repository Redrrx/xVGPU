#version 320 es
// Measure distance to an edge at two precisions.
precision mediump int;
precision mediump float;
layout(location=0) out highp vec4 color;
void main() {
    highp vec2 p=(gl_FragCoord.xy-vec2(128.13,127.72))/128.0;
    vec2 q=p;
    float d=dot(q,q);
    color=vec4(sqrt(d),q.x/sqrt(d),q.x*inversesqrt(d),p.x/length(p));
}
