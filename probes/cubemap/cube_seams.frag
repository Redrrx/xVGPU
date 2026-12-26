// Sample just to either side of a cube edge.
#version 450
layout(set=0,binding=0) uniform samplerCube tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    float d=(gl_FragCoord.x-128.0)/65536.0;
    result=texture(tex,vec3(1.0,uv.y*2.0-1.0,1.0+d));
}
