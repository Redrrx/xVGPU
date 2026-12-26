// Write 16 math results in four horizontal bands.
#version 450

layout(location = 0) out vec4 color;

layout(push_constant) uniform PC {
    vec2 size;
};

void main() {
    uint px  = uint(gl_FragCoord.x - 0.5);
    uint py  = uint(gl_FragCoord.y - 0.5);
    uint band = py / 64u;
    uint row  = py % 64u;
    uint idx  = row * 256u + px;
    float x = uintBitsToFloat(0x3f800000u + idx * 512u);
    float y = uintBitsToFloat(0x40000000u + idx * 512u);

    vec4 o;
    if (band == 0u) {
        o.r = sqrt(x);
        o.g = inversesqrt(x);
        o.b = 1.0 / x;
        o.a = sin(x);
    } else if (band == 1u) {
        o.r = cos(x);
        o.g = exp2(x);
        o.b = log2(x);
        o.a = tan(x);
    } else if (band == 2u) {
        o.r = atan(x);
        o.g = atan(x, y);
        o.b = pow(x, y);
        o.a = exp(x);
    } else {
        o.r = log(x);
        o.g = fma(x, y, x);
        o.b = x * y + x;
        o.a = floor(x * 1000.0);
    }
    color = o;
}
