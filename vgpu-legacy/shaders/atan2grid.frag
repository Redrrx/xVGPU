#version 450

/* atan2 over the full plane: x,y in ~[-2,2] -> all four quadrants + |x|<>|y|.
 * Verifies NV's atan2 quadrant wrapper (pi flip for x<0, sign of y). */

layout(location = 0) out vec4 color;
layout(push_constant) uniform PC { vec2 size; };

void main() {
    uint px = uint(gl_FragCoord.x - 0.5);
    uint py = uint(gl_FragCoord.y - 0.5);
    float x = (float(px) - 127.5) * (1.0 / 64.0);   /* ~[-2,2], never exactly 0 */
    float y = (float(py) - 127.5) * (1.0 / 64.0);
    color = vec4(atan(y, x), x, y, 1.0);            /* R = atan2(y,x) */
}
