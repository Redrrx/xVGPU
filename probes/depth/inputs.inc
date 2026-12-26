// Draw three bands below, at and above the depth limit.
static int depth_bands(Vertex *v) {
    int n = 0;
    for (int i = 0; i < 3; i++)
        n = quad(v,n,8+82*i,16,76,224,i==0,i==1,i==2,(i+1)*.25f);
    return n;
}
