// Draw the same gray ramp on every row without dithering.
#version 450
layout(location=0) out vec4 color;
void main() {
    float v=gl_FragCoord.x/256.0;
    color=vec4(v,v,v,1);
}
