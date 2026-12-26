// Set a different W at each corner.
#version 450
layout(location=0) in vec2 pos;
layout(location=1) in vec4 attr;
layout(location=0) out vec4 v;
void main() {
    gl_Position=vec4((pos/128.0-1.0)*attr.w,0,attr.w);
    v=vec4(attr.rgb,1);
}
