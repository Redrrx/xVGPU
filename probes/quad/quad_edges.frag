// Read horizontal and vertical changes along triangle edges.
#version 450
layout(location=0) in vec4 v;
layout(location=0) out vec4 result;
void main() {
    result=vec4(v.r,dFdxFine(v.r),dFdyFine(v.r),1);
}
