// Set depth and W separately at each corner.
#version 450
layout(location=0) in vec2 pos;
layout(location=1) in vec4 zAndW;
void main() { gl_Position=vec4((pos/128.0-1.0)*zAndW.g,zAndW.r*zAndW.g,zAndW.g); }
