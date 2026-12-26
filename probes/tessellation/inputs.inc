// Build a grid of patches with different segment counts.
static int patch_grid(Vertex *v) {
    for (int i=0;i<64;i++) {
        float x=(i%8)*32+2,y=(i/8)*32+2;
        float level=1+i+probe_page/65536.0f;
        v[i*3]=(Vertex){x,y,level,0,0,1};
        v[i*3+1]=(Vertex){x+28,y,level,0,0,1};
        v[i*3+2]=(Vertex){x,y+28,level,0,0,1};
    }
    return 192;
}
