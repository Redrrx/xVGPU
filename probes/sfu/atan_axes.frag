// Read atan2 on and near both axes.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p = ivec2(gl_FragCoord.xy);
    int i = 256*p.y + p.x;
    float t = float((i>>1)&16383)/1048576.0;
    float u = (i & 1)==0 ? t : -t;
    color = vec4(atan(u, 1.0), atan(u,-1.0), atan(1.0,u), atan(-1.0,u));
}
