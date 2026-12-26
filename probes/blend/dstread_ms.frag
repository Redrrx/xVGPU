// Multiply source and destination colors at each sample.
#version 450
layout(location=0) in vec4 src;
layout(input_attachment_index=0,set=0,binding=0) uniform subpassInputMS target;
layout(location=0) out vec4 color;
void main() {
    vec4 dst = subpassLoad(target, gl_SampleID);
    color = vec4(src.rgb*dst.rgb, src.a + dst.a*(1.0-src.a));
}
