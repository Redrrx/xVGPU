#version 320 es
// fp16 fma-contraction GROUPING probe. The coverage `dx²+dy²` and similar are
// fadd(fmul,fmul); LLVM contracts ONE product into the fma. Which one NV picks =
// the grouping rule. Compute r = a*b + c*d in fp16 with runtime a,b,c,d (no const
// fold). Compare NV's r offline to: separate (2-round), fma(a,b,c*d) [fuse 1st],
// fma(c,d,a*b) [fuse 2nd]. Whichever NV matches = NV's contraction grouping.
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

    // R = the natural a*b + c*d (what the compiler/HW chooses)
    mediump float r = a * b + c * d;
    color = vec4(r, a, b, c);   // also export a,b for offline reconstruction (d derivable)
}
