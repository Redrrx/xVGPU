// Truncate, round and take the floor of each input.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    float x=(float(i)-32768.0)/256.0;
    color=vec4(x,trunc(x),roundEven(x),floor(x));
}
