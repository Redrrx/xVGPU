// Read pixel depth and its horizontal and vertical changes.
#version 450
layout(location=0) out vec4 result;
void main(){ result=vec4(gl_FragCoord.z,gl_FragCoord.w,dFdx(gl_FragCoord.z),dFdy(gl_FragCoord.z)); }
