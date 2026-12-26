// Blur each pixel with a 5 by 5 grid of samples.
#version 450

layout(set = 0, binding = 0) uniform sampler2D u_tex;

layout(location = 0) in vec2 frag_uv;
layout(location = 0) out vec4 color;

void main() {
    vec2 stepUV = 1.0 / vec2(textureSize(u_tex, 0));
    vec2 dx = vec2(stepUV.x, 0.0);
    vec2 dy = vec2(0.0, stepUV.y);

    float k[5] = float[](0.0625, 0.25, 0.375, 0.25, 0.0625);

    vec4 sum = vec4(0.0);
    for (int i = -2; i <= 2; i++) {
        for (int j = -2; j <= 2; j++) {
            vec2 uv = frag_uv + float(i) * dx + float(j) * dy;
            sum += k[i + 2] * k[j + 2] * texture(u_tex, uv);
        }
    }
    color = sum;
}
