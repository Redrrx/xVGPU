// Compute roots, reciprocals and acos from a uniform value.
#version 450

layout(location = 0) out vec4 color;

layout(push_constant) uniform PC {
    vec2 size;
};

void main() {
    float u = size.x / 256.0;
    float s = sqrt(u + 1.0);
    float r = inversesqrt(u + 2.0);
    float c = 1.0 / (u + 3.0);
    float a = acos(u * 0.25);
    color = vec4(s, r, c, a);
}
