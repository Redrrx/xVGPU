// Blend neighboring texels from the first draw.
#version 450
layout(set=0,binding=0) uniform sampler2D tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 result;
void main() {
    result=texture(tex,uv+vec2(0.375,-0.25)/256.0);
}
