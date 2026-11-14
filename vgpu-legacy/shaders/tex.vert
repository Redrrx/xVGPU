#version 450

/* Vertex: pos (xy) + texcoord packed into the rgba slot
 * (we reuse the existing Vertex struct: r,g = u,v; b,a unused). */
layout(location = 0) in vec2 pos;
layout(location = 1) in vec4 vert_color;

layout(location = 0) out vec2 frag_uv;

layout(push_constant) uniform PC {
    vec2 size;
};

void main() {
    vec2 ndc = pos / (size * 0.5) - 1.0;
    gl_Position = vec4(ndc, 0.0, 1.0);
    frag_uv = vert_color.xy;
}
