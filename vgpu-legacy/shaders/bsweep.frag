#version 450

/* NV ROP blend-rounding oracle for XOR factors: out = src*(1-Da) + dst*(1-Sa).
 * Drawn as TWO fullscreen quads in ONE draw with XOR blending enabled:
 *   quad 1 (flag=0) lands on the transparent-zero clear, so the blend writes
 *          the DST pattern exactly (src*(1-0) + 0*(1-Sa) = src);
 *   quad 2 (flag=1) XOR-blends the SRC pattern over that dst.
 * vert_color.r = flag (0=dst pass, 1=src pass); vert_color.g = slice select.
 * All inputs are exact u8/255 grid values derived from integer gl_FragCoord,
 * so the 256x256 frame samples every (value, alpha) pair of the slice:
 *   slice A (g=0):   dst=(y,y,y,255)/255  src=(0,0,0,x)/255
 *                    -> out_c isolates ONE product: d*(255-x)/255
 *   slice B (g=1):   dst=(y,y,y,y)/255    src=(x,x,x,255)/255
 *                    -> out_c isolates the OTHER product: s*(255-y)/255
 *   slice C (g=0.5): dst=(y,y,y,160)/255  src=(x,x,x,96)/255
 *                    -> out_c = the two-product SUM over all (s,d) pairs.
 *   slice D (g=0.25): OFF-GRID src color (Skia AA folds coverage into src,
 *                    so real blend inputs are fp values between u8 steps):
 *                    s_c = (x + y/256)/255 (16-bit sweep), s_a=255,
 *                    dst=(77,77,77,128)/255 -> out_c = s'*(127/255).
 *                    Reveals NV's src-input quantization before the ROP.
 *   slice E (g=0.75): OFF-GRID src ALPHA: s_a = (x + y/256)/255,
 *                    s_c=200/255, dst=(100,100,100,200)/255
 *                    -> factor (1-Sa') computed from an off-grid alpha. */

layout(location = 0) in vec4 frag_color;
layout(location = 0) out vec4 color;

void main() {
    float px = floor(gl_FragCoord.x);   /* 0..255 */
    float py = floor(gl_FragCoord.y);
    float fx = px / 255.0;
    float fy = py / 255.0;
    bool src_pass = frag_color.r > 0.5;
    float slice = frag_color.g;

    float fg = (px + py / 256.0) / 255.0;     /* off-grid 16-bit sweep */

    vec4 o;
    if (slice < 0.1) {                        /* A (g=0) */
        o = src_pass ? vec4(0.0, 0.0, 0.0, fx)
                     : vec4(fy, fy, fy, 1.0);
    } else if (slice < 0.3) {                 /* D (g=0.25) */
        o = src_pass ? vec4(fg, fg, fg, 1.0)
                     : vec4(77.0 / 255.0, 77.0 / 255.0, 77.0 / 255.0, 128.0 / 255.0);
    } else if (slice < 0.45) {                /* F (g=0.4): ON-grid alpha,
                                                 same constants as E — the
                                                 out(sa8) lookup table */
        o = src_pass ? vec4(200.0 / 255.0, 200.0 / 255.0, 200.0 / 255.0, fx)
                     : vec4(100.0 / 255.0, 100.0 / 255.0, 100.0 / 255.0, 200.0 / 255.0);
    } else if (slice < 0.625) {               /* C (g=0.5) */
        o = src_pass ? vec4(fx, fx, fx, 96.0 / 255.0)
                     : vec4(fy, fy, fy, 160.0 / 255.0);
    } else if (slice < 0.875) {               /* E (g=0.75) */
        o = src_pass ? vec4(200.0 / 255.0, 200.0 / 255.0, 200.0 / 255.0, fg)
                     : vec4(100.0 / 255.0, 100.0 / 255.0, 100.0 / 255.0, 200.0 / 255.0);
    } else {                                  /* B (g=1) */
        o = src_pass ? vec4(fx, fx, fx, 1.0)
                     : vec4(fy, fy, fy, fy);
    }
    color = o;
}
