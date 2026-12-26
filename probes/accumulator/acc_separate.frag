// Round each product before adding it to the sum.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    float delta=uintBitsToFloat(0x33000000u+(uint(p.x)<<16)+uint(page));
    float y=uintBitsToFloat(0x3f800000u+(uint(page)<<7));
    precise float x=1.0;
    for (int j=0;j<p.y;j++) { precise float term=y*delta; x+=term; }
    result=vec4(delta,y,float(p.y),x);
}
