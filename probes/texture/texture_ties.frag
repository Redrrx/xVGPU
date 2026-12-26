// Read all 65,536 pairs of bilinear weights.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    vec2 st = floor(gl_FragCoord.xy) / 256.0;
    color = texture(tex, (0.5+st)*0.5);
}
