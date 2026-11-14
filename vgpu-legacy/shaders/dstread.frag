#version 450

layout(location = 0) in vec4 frag_color;
layout(location = 0) out vec4 color;

/* Color attachment also bound as input attachment for dst-read. */
layout(input_attachment_index = 0, set = 0, binding = 0) uniform subpassInput u_dst;

void main() {
    vec4 dst = subpassLoad(u_dst);
    /* Canvas2D "multiply" emulated in shader: out.rgb = src.rgb * dst.rgb,
     * out.a = src.a + dst.a * (1 - src.a). Use unpremultiplied for clarity. */
    vec4 src = frag_color;
    color.rgb = src.rgb * dst.rgb;
    color.a   = src.a + dst.a * (1.0 - src.a);
}
