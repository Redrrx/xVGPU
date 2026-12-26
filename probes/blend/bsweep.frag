// Set the color and alpha used to measure blend rounding.
#version 450

layout(location = 0) in vec4 frag_color;
layout(location = 0) out vec4 color;

void main() {
    float px = floor(gl_FragCoord.x);
    float py = floor(gl_FragCoord.y);
    float fx = px / 255.0;
    float fy = py / 255.0;
    bool src_pass = frag_color.r > 0.5;
    float slice = frag_color.g;

    float fg = (px + py / 256.0) / 255.0;

    vec4 o;
    if (slice < 0.1) {
        o = src_pass ? vec4(0.0, 0.0, 0.0, fx)
                     : vec4(fy, fy, fy, 1.0);
    } else if (slice < 0.3) {
        o = src_pass ? vec4(fg, fg, fg, 1.0)
                     : vec4(77.0 / 255.0, 77.0 / 255.0, 77.0 / 255.0, 128.0 / 255.0);
    } else if (slice < 0.45) {
        o = src_pass ? vec4(200.0 / 255.0, 200.0 / 255.0, 200.0 / 255.0, fx)
                     : vec4(100.0 / 255.0, 100.0 / 255.0, 100.0 / 255.0, 200.0 / 255.0);
    } else if (slice < 0.625) {
        o = src_pass ? vec4(fx, fx, fx, 96.0 / 255.0)
                     : vec4(fy, fy, fy, 160.0 / 255.0);
    } else if (slice < 0.875) {
        o = src_pass ? vec4(200.0 / 255.0, 200.0 / 255.0, 200.0 / 255.0, fg)
                     : vec4(100.0 / 255.0, 100.0 / 255.0, 100.0 / 255.0, 200.0 / 255.0);
    } else {
        o = src_pass ? vec4(fx, fx, fx, 1.0)
                     : vec4(fy, fy, fy, fy);
    }
    color = o;
}
