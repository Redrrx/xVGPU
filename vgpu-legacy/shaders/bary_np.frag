#version 450
#extension GL_EXT_fragment_shader_barycentric : require

layout(location = 0) out vec4 out_color;

void main() {
    // LINEAR (no-perspective) barycentric weights = the raw affine plane setup,
    // BEFORE the perspective divide. Isolates the setup coefficients from the
    // 1/w divide that gl_BaryCoordEXT (perspective) applies.
    out_color = vec4(gl_BaryCoordNoPerspEXT, 1.0);
}
