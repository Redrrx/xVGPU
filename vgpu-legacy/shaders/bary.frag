#version 450
#extension GL_EXT_fragment_shader_barycentric : require

layout(location = 0) out vec4 out_color;

void main() {
    // Output raw barycentric weights as RGB
    // gl_BaryCoordEXT.x = weight for vertex 0
    // gl_BaryCoordEXT.y = weight for vertex 1
    // gl_BaryCoordEXT.z = weight for vertex 2 (= 1 - x - y)
    out_color = vec4(gl_BaryCoordEXT, 1.0);
}
