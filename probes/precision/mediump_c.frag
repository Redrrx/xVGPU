#version 320 es
// Compute length, blends, powers and logarithms at medium precision.
precision mediump int;
precision mediump float;
layout(location=0) out highp vec4 color;
void main() {
    highp ivec2 p=ivec2(gl_FragCoord.xy);
    float a=(float(p.x)+1.0)/128.0, b=(float(p.y)+1.0)/128.0, c=0.333251953125;
    color=vec4(length(vec2(a,b)),mix(a,b,c),exp2(a),log2(a));
}
