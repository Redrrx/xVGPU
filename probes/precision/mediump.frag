#version 320 es
// Read rounded uniform values and half-step sums.
precision mediump int;
precision mediump float;
layout(std140,binding=0) uniform Inputs { vec2 size; vec4 values; } u;
layout(location=0) out highp vec4 color;
void main() {
    float a=u.size.x*8193.0, b=u.values.x, c=u.size.x+0.00048828125;
    color=vec4(a-8192.0,b-8192.0,(c-1.0)*2048.0,u.size.x);
}
