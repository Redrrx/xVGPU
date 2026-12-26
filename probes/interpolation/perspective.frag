// Read values with and without perspective correction.
#version 450
layout(location=0) in float perspectiveValue;
layout(location=1) noperspective in float affineValue;
layout(location=0) out vec4 color;
void main() {
    color = vec4(perspectiveValue, affineValue, gl_FragCoord.w, 1);
}
