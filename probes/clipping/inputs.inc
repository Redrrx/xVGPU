// Move one triangle vertex across each clip plane.
static int clip_plane(Vertex *v,int axis) {
    float shift=((int)probe_page-32768)/65536.0f;
    v[0]=(Vertex){-.75f,-.75f,.5f,1,0,1};
    v[1]=(Vertex){ .75f,-.625f,.5f,1,1,0};
    v[2]=(Vertex){ .125f,.875f,.5f,1,.25f,.75f};
    switch (axis) {
    case 0:v[0].x=-1+shift;break;
    case 1:v[1].x=1-shift;break;
    case 2:v[0].y=-1+shift;break;
    case 3:v[2].y=1-shift;break;
    case 4:v[2].r=shift;break;
    case 5:v[2].r=1-shift;break;
    case 6:v[2].g=shift;v[2].r=.125f;break;
    case 7:v[2].x=1.25f;v[2].r=-.125f;v[2].g=1+shift;break;
    case 8:v[2].b=shift;break;
    }
    return 3;
}
static int clip_left(Vertex *v) { return clip_plane(v,0); }
static int clip_right(Vertex *v) { return clip_plane(v,1); }
static int clip_bottom(Vertex *v) { return clip_plane(v,2); }
static int clip_top(Vertex *v) { return clip_plane(v,3); }
static int clip_near(Vertex *v) { return clip_plane(v,4); }
static int clip_far(Vertex *v) { return clip_plane(v,5); }
static int clip_eye(Vertex *v) { return clip_plane(v,6); }
static int clip_corner(Vertex *v) { return clip_plane(v,7); }
static int clip_user(Vertex *v) { return clip_plane(v,8); }
