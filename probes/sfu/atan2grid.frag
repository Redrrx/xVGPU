// Read atan2 in all four quadrants.
#version 450

layout(location = 0) out vec4 color;
layout(push_constant) uniform PC { vec2 size; };

void main() {
    uint px = uint(gl_FragCoord.x - 0.5);
    uint py = uint(gl_FragCoord.y - 0.5);
    float x = (float(px) - 127.5) * (1.0 / 64.0);
    float y = (float(py) - 127.5) * (1.0 / 64.0);
    color = vec4(atan(y, x), x, y, 1.0);
}
