// Read all 65,536 normalized 16-bit values as floats.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    ivec2 pos=ivec2(p.x&15,p.x>>4);
    color=texelFetch(tex,p,0);
}
