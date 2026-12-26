// Read sine, cosine and tangent over several cycles.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    float x = (float(i)-32768.0)*0.03125;
    color = vec4(sin(x), cos(x), tan(x), x);
}
