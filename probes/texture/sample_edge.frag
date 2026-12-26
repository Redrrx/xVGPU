// Sample 4,096 positions between two texels.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = p.x + 256*p.y;
    float u = 0.25 + float(i%4096)/8192.0;
    float v = (float(i/4096)+0.5)/float(textureSize(tex,0).y);
    color = texture(tex,vec2(u,v));
}
