// Write a float ramp to the red channel.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) out vec4 color;
void main() {
    color = vec4(texelFetch(tex, ivec2(gl_FragCoord.xy), 0).r, 0, 0, 1);
}
