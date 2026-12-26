// Sample on either side of a vertical rounding boundary.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    vec2 t=0.25+gl_FragCoord.xy/512.0;
    vec2 dy=vec2(0,1.0/65536.0);
    color=vec4(texture(tex,t-dy).b,texture(tex,t).b,texture(tex,t+dy).b,t.y);
}
