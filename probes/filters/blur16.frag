// Sum 16 weighted samples in FP16.
#version 450
#extension GL_EXT_shader_explicit_arithmetic_types_float16 : require
precision mediump int;
precision highp float;
layout(location=0) in vec2 uv;
layout(set=0,binding=0) uniform sampler2D tex;
layout(set=0,binding=1) uniform Taps { mediump vec4 weight[4]; };
layout(location=0) out vec4 color;
void main() {
    vec2 dx = vec2(1.0/float(textureSize(tex,0).x), 0);
    float16_t acc = float16_t(0);
    #define TAP(k) acc = fma(float16_t(texture(tex, uv + (float(k)-7.5)*dx).r), float16_t(weight[(k)/4][(k)%4]), acc)
    TAP(0); TAP(1); TAP(2); TAP(3);
    TAP(4); TAP(5); TAP(6); TAP(7);
    TAP(8); TAP(9); TAP(10); TAP(11);
    TAP(12); TAP(13); TAP(14); TAP(15);
    color = vec4(vec3(float(acc)),1);
}
