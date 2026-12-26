// Vary color and alpha across the image.
#version 450
layout(location=0) out vec4 result;
void main() {
    vec2 v=gl_FragCoord.xy/256.0;
    result=vec4(v.x,1.0-v.y,v.x*v.y,v.y);
}
