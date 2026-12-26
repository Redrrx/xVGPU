// Read the change in a value across neighboring pixels.
#version 450
layout(location=0) out vec4 color;
void main() {
    float z = gl_FragCoord.x * gl_FragCoord.y;
    color = vec4(dFdx(z), dFdy(z), dFdxFine(z), dFdyCoarse(z));
}
