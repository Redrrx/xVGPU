// Change the order of four terms in a dot product.
#version 450
layout(location=0) out vec4 color;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    int i=256*p.y+p.x;
    vec4 a=vec4(float(p.x)+1.0,float(p.y)+1.0,-float(p.x)-1.0,-float(p.y)-1.0);
    vec4 b=vec4(1.0000001,0.33333334,1,0.33333331);
    color=vec4(dot(a,b),dot(a.yxwz,b.yxwz),dot(a.xzyw,b.xzyw),dot(a.wzyx,b.wzyx));
}
