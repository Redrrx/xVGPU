// Sample on either side of a horizontal rounding boundary.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    vec2 p = floor(gl_FragCoord.xy);
    vec2 f = (p + 0.5)/256.0;
    vec2 t = (0.5+f)*0.5;
    vec2 e = vec2(1.0/65536.0, 0);
    color = vec4(texture(tex, t-e).g, texture(tex, t).g,
                 texture(tex, t+e).g, texture(tex, t).b);
}
