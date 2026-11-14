#version 450

/* Fullscreen triangle. Three vertices generated from gl_VertexIndex (0,1,2):
 * idx 0 -> (-1,-1), idx 1 -> ( 3,-1), idx 2 -> (-1, 3)
 * The triangle covers the entire NDC viewport with no vertex buffer needed. */

void main() {
    vec2 p = vec2(
        float((gl_VertexIndex << 1) & 2) * 2.0 - 1.0,
        float(gl_VertexIndex & 2) * 2.0 - 1.0
    );
    gl_Position = vec4(p, 0.0, 1.0);
}
