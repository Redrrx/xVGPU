// Vary the order of the two products in a dot product.
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_float16 : require
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    f16vec2 a = f16vec2((vec2(p)+1.0)/256.0);
    f16vec2 b = f16vec2(0.3333, -0.812);
    precise f16vec2 products = a*b;
    color = vec4(float(dot(a,b)),float(fma(a.x,b.x,products.y)),
                 float(fma(a.y,b.y,products.x)),float(products.x+products.y));
}
