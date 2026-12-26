// Add and subtract a constant or a uniform value.
#version 450
layout(std140,binding=0) uniform Paint { vec2 size; vec4 values; };
layout(location=0) out vec4 color;
void main() {
    float x=gl_FragCoord.x/256.0;
    color=vec4((x+0.33333334)-0.33333334,(x+values.z)-values.z,1.0/3.0,values.z);
}
