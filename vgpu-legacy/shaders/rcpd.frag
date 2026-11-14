#version 450

/* Isolate the atan rcp residual: compute NV's atan denominator D(w) exactly as
 * the atan SASS does, and output D and 1.0/D (= NV's MUFU.RCP). Compare to our
 * offline D and rcp.approx(D) table -> is the residual the D math or the rcp table? */

layout(location = 0) out vec4 color;
layout(push_constant) uniform PC { vec2 size; };

void main() {
    uint px  = uint(gl_FragCoord.x - 0.5);
    uint py  = uint(gl_FragCoord.y - 0.5);
    uint idx = py * 256u + px;
    float t  = float(idx) / 65535.0;
    float u  = t;                 /* [0,1] */
    float w  = u * u;
    float d  = w + 11.33538818359375;
    d        = fma(w, d, 28.84246826171875);
    float D  = fma(w, d, 19.6966705322265625);
    color = vec4(D, 1.0 / D, w, u);   /* R=D  G=rcp(D)  B=w  A=u */
}
