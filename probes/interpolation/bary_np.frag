// Read corner weights without perspective correction.
#version 450
#extension GL_EXT_fragment_shader_barycentric : require

layout(location = 0) out vec4 out_color;

void main() {
    out_color = vec4(gl_BaryCoordNoPerspEXT, 1.0);
}
