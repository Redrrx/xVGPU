# Adapt the shared GLSL bindings and vertex built-ins to OpenGL ES.
NR == 1 {
    print "#version 320 es"
    if (FILENAME ~ /perspective\./) print "#extension GL_NV_shader_noperspective_interpolation : require"
    print "precision highp float; precision highp int; precision highp sampler2D;"
    print "precision highp sampler2DShadow; precision highp sampler3D; precision highp samplerCube;"
}
/^#version/ { next }
{
    sub(/set[ ]*=[ ]*0,[ ]*/, "")
    sub(/layout\(push_constant\) uniform PC/, "layout(std140,binding=2) uniform " (FILENAME ~ /\.vert$/ ? "VertexPC" : "FragmentPC"))
    sub(/layout\(binding[ ]*=[ ]*0\) uniform Paint/, "layout(std140,binding=0) uniform Paint")
    gsub(/gl_VertexIndex/, "gl_VertexID")
    gsub(/gl_InstanceIndex/, "gl_InstanceID")
    if (FILENAME ~ /depth\.vert$/) sub(/value\.a, 1/, "2.0*value.a-1.0, 1")
    if (FILENAME ~ /\.vert$/) gsub(/size/, "vertexSize")
    print
}
