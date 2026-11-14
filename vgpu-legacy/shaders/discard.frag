#version 450

layout(location = 0) in vec4 frag_color;
layout(location = 0) out vec4 color;

void main() {
    /* Discard fragments where gl_FragCoord.x is past 160 — leaves a clean
     * cut at x=160 on the rendered triangle. Tests `discard` keyword codegen
     * + that NV and LV agree on which pixel centers pass the test. */
    if (gl_FragCoord.x > 160.0) {
        discard;
    }
    color = frag_color;
}
