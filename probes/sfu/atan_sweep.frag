// Vary the inputs to atan and atan2.
#version 450

layout(location = 0) out vec4 color;

layout(push_constant) uniform PC {
    vec2 size;
};

void main() {
    uint px  = uint(gl_FragCoord.x - 0.5);
    uint py  = uint(gl_FragCoord.y - 0.5);
    uint idx = py * 256u + px;
    float t  = float(idx) / 65535.0;

    vec4 o;
    o.r = atan(t);
    o.g = atan(1.0 + t * 8.0);
    o.b = atan(t, 1.0);
    o.a = atan(1.0, t);
    color = o;
}
