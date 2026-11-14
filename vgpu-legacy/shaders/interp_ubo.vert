#version 450

layout(location = 0) in vec2 pos;
layout(location = 1) in vec4 vert_color;

layout(location = 0) out vec4 frag_color;

/* UBO instead of push constant — matches Skia's per-paint uniform layout. */
layout(set = 0, binding = 0) uniform PaintUBO {
    vec2 size;
    vec4 fill;
};

void main() {
    vec2 ndc = pos / (size * 0.5) - 1.0;
    gl_Position = vec4(ndc, 0.0, 1.0);
    frag_color = vert_color;
}
