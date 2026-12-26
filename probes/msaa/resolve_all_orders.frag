// Try every order of four or eight sample colors.
#version 450
layout(push_constant) uniform PC { vec2 size; float samples; float page; };
layout(location=0) out vec4 result;
void main() {
    ivec2 p=ivec2(gl_FragCoord.xy);
    uint i=uint(256*p.y+p.x);
    int n=int(samples);
    uint order=i%(n==8?40320u:24u);
    int remaining[8]=int[](0,1,2,3,4,5,6,7);
    int value=0;
    for(int k=0;k<n;k++) {
        uint count=uint(n-k);
        int index=int(order%count);
        order/=count;
        if (k==gl_SampleID) value=remaining[index];
        remaining[index]=remaining[n-1-k];
    }
    result=vec4(value*31,(value*73)&255,value==0?255:0,(value*17+int(page))&255)/255.0;
}
