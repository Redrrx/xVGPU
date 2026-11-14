#version 450

/* fp32 ALU / transcendental gap-map. Y selects the op-set (4 bands of 64 rows);
 * within a band each pixel maps to an exact fp32 input x in [1,2) (16384
 * samples, ~512-ULP step) and a second operand y in [2,4). Output is raw fp32
 * to a R32G32B32A32_SFLOAT target so result bits are preserved verbatim.
 * Run on NV and Lavapipe, diff per channel/band -> which ops diverge. */

layout(location = 0) out vec4 color;

layout(push_constant) uniform PC {
    vec2 size;   /* pushed by harness (256,256) */
};

void main() {
    uint px  = uint(gl_FragCoord.x - 0.5);
    uint py  = uint(gl_FragCoord.y - 0.5);
    uint band = py / 64u;                 /* 0..3 op-set */
    uint row  = py % 64u;
    uint idx  = row * 256u + px;          /* 0..16383 */
    float x = uintBitsToFloat(0x3f800000u + idx * 512u);  /* [1,2) */
    float y = uintBitsToFloat(0x40000000u + idx * 512u);  /* [2,4) */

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
        o.g = atan(x, y);                 /* atan2 */
        o.b = pow(x, y);
        o.a = exp(x);
    } else {
        o.r = log(x);
        o.g = fma(x, y, x);               /* OpExtInst Fma */
        o.b = x * y + x;                  /* OpFMul+OpFAdd (contraction test) */
        o.a = floor(x * 1000.0);
    }
    color = o;
}
