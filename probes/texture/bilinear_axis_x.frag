// Read blend weights while moving one texel horizontally.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    float f=(floor(gl_FragCoord.y)*256.0+floor(gl_FragCoord.x))/65536.0;
    vec2 t=vec2(f,0.5);
    result=texture(tex,(0.5+t)*0.5);
}
