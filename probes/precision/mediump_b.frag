#version 320 es
// Compute roots, reciprocals and dot products at medium precision.
precision mediump int;
precision mediump float;
layout(location=0) out highp vec4 color;
void main() {
    highp ivec2 p=ivec2(gl_FragCoord.xy);
    float a=(float(p.x)+1.0)/128.0, b=(float(p.y)+1.0)/128.0, c=0.333251953125;
    color=vec4(1.0/a,inversesqrt(a),sqrt(a),dot(vec2(a,b),vec2(c,a)));
}
