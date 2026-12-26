// Read a pixel value and its changes along both axes.
#version 450
layout(location=0) in vec4 frag_color;
layout(location=0) out vec4 color;
void main() {
    color=vec4(frag_color.r,dFdx(frag_color.r),dFdy(frag_color.r),1);
}
