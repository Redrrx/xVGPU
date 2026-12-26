// Read the three corner weights at the pixel center.
#version 450
#extension GL_EXT_fragment_shader_barycentric : require

layout(location = 0) out vec4 out_color;

void main() {
    out_color = vec4(gl_BaryCoordEXT, 1.0);
}
