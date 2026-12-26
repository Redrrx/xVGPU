// Subtract one from a product close to one.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    float x = 1.0+float(i)/16777216.0;
    float y = 2.0-x;
    precise float product = x*y;
    precise float separate = product - 1.0;
    color = vec4(fma(x,y,-1.0), separate, x*y-1.0, x);
}
