#version 320 es
// Add two products at medium precision.
precision highp int;
precision mediump float;

layout(location = 0) out vec4 color;

void main() {
    int px = int(gl_FragCoord.x - 0.5);
    int py = int(gl_FragCoord.y - 0.5);
    mediump float a = float((px * 7 + 3) & 255) * (1.0 / 255.0);
    mediump float b = float((py * 11 + 5) & 255) * (1.0 / 255.0);
    mediump float c = float((px * 13 + py * 17) & 255) * (1.0 / 255.0);
    mediump float d = float((px * 5 + py * 3 + 1) & 255) * (1.0 / 255.0);

    mediump float r = a * b + c * d;
    color = vec4(r, a, b, c);
}
