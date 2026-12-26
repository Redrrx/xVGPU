// Set a clip distance for each vertex.
#version 450
layout(location=0) in vec2 pos;
layout(location=1) in vec4 data;
layout(location=0) out vec4 varyingValue;
void main() {
    gl_Position=vec4(pos,data.rg);
    varyingValue=vec4(data.ba,0,1);
    gl_ClipDistance[0]=data.b;
}
