// Vary triangle corners, vertex colors and winding order.
static int snap_ties(Vertex *v) {
    int n = 0;
    for (int y = 0; y < 256; y++) {
        float d = ((y % 3) - 1) / 65536.0f;
        float p = 128.5f + ((y / 3) % 2 ? -1 : 1) / 512.0f + d;
        n = quad(v, n, 0, y, p, 1, 1, 1, 1, 1);
        n = quad(v, n, p+64, y, 32, 1, 1, 1, 1, 1);
    }
    return n;
}

static int gradient_x(Vertex *v) {
    v[0] = (Vertex){0,0,0,1,0.17f,1};
    v[1] = (Vertex){243.25f,0,1,0,0.83f,1};
    v[2] = (Vertex){0,256,0,1,0.17f,1};
    return 3;
}

static int gradient_y(Vertex *v) {
    int n = gradient_x(v);
    for (int i = 0; i < n; i++) {
        float x = v[i].x;
        v[i].x = v[i].y;
        v[i].y = x;
    }
    return n;
}

static int gradient_combo(Vertex *v) {
    int n = 0;
    for (int i = 0; i < 64; i++) {
        float x = (i%8)*32, y = (i/8)*32, d = (i/2)/256.0f;
        Vertex a = {x+1+d,y+3,.03f,.61f,.82f,1};
        Vertex b = {x+30,y+7+d,.72f,.24f,.19f,1};
        v[n++] = i%2 ? b : a;
        v[n++] = i%2 ? a : b;
        v[n++] = (Vertex){x+9,y+31,.31f,.89f,.47f,1};
    }
    return n;
}

static float bits32(uint32_t bits) {
    float x;
    memcpy(&x,&bits,sizeof(x));
    return x;
}

enum { PRODUCT, CARRY, EXCHANGE, DIFFERENCE, CANCEL, EXPONENT, SIGN, AREA, ANCHOR, WINDING, SLIVER, QUAD, TRANSLATE };

static int setup_tiles(Vertex *v, int kind) {
    static const unsigned order[6][3]={{0,1,2},{1,2,0},{2,0,1},{1,0,2},{0,2,1},{2,1,0}};
    for (unsigned i=0;i<256;i++) {
        unsigned k=probe_page*256+i;
        float x=16*(i%16)+1, y=16*(i/16)+1;
        float t=bits32(0x3f800000u+k);
        Vertex a={x,y,0,1,0,1}, b={x+12.3125f,y+1,1,0,0,1}, c={x+2,y+12.75f,0,0,1,1};
        unsigned permutation=0;
        switch (kind) {
        case PRODUCT: b.r=t; break;
        case CARRY: b.r=bits32(0x40000000u-128+k); break;
        case EXCHANGE: {
            float v0=(256+((k>>1)&255))/256.0f, v1=(256+((k>>9)&255))/256.0f;
            b.y=y; c.x=x;
            c.y=y+6*((i&1)?v1:v0); b.r=(i&1)?v0:v1;
            b.g=v0; c.b=v1;
            break;
        }
        case DIFFERENCE: a.r=c.r=bits32(0x44800000u+(probe_page<<7)); b.r=bits32(0x44800000u+(probe_page<<7)+i); break;
        case CANCEL: b.r=1; c.r=bits32(0x414c0000u-128+i+probe_page*256); break;
        case EXPONENT: b.r=bits32(((i%254+1)<<23)|(probe_page*127u)); break;
        case SIGN: a.r=0; b.r=t; c.r=-t; a.g=0; b.g=-t; c.g=t; break;
        case AREA: b.y=y; c.x=x; b.x=x+2+(k%3072)/256.0f; break;
        case ANCHOR: b.y=y+((int)(i%3)-1)/256.0f; b.x+=((i/3)+probe_page%128)/256.0f; break;
        case WINDING: permutation=(i+probe_page)%6; break;
        case SLIVER: b=(Vertex){x+13,y+13,1,0,0,1}; c=(Vertex){x+6,y+6+((int)i-128)/256.0f,0,0,1,1}; break;
        case QUAD: {
            int dx=i&1,dy=(i>>1)&1;
            a.x+=dx; b.x+=dx; c.x+=dx;
            a.y+=dy; b.y+=dy; c.y+=dy;
            b.r=bits32(0x3f800000u+(k>>2)); break;
        }
        case TRANSLATE: {
            float dx=(i%16)/16.0f,dy=(i/16)/16.0f;
            a.x+=dx; b.x+=dx; c.x+=dx;
            a.y+=dy; b.y+=dy; c.y+=dy;
            break;
        }
        }
        Vertex triangle[]={a,b,c};
        for (int j=0;j<3;j++) v[i*3+j]=triangle[order[permutation][j]];
    }
    return 768;
}

static int setup_product(Vertex *v) { return setup_tiles(v,PRODUCT); }
static int setup_carry(Vertex *v) { return setup_tiles(v,CARRY); }
static int setup_exchange(Vertex *v) { return setup_tiles(v,EXCHANGE); }
static int setup_difference(Vertex *v) { return setup_tiles(v,DIFFERENCE); }
static int setup_cancel(Vertex *v) { return setup_tiles(v,CANCEL); }
static int setup_exponent(Vertex *v) { return setup_tiles(v,EXPONENT); }
static int setup_sign(Vertex *v) { return setup_tiles(v,SIGN); }
static int setup_area(Vertex *v) { return setup_tiles(v,AREA); }
static int setup_anchor(Vertex *v) { return setup_tiles(v,ANCHOR); }
static int setup_winding(Vertex *v) { return setup_tiles(v,WINDING); }
static int setup_sliver(Vertex *v) { return setup_tiles(v,SLIVER); }
static int setup_quad(Vertex *v) { return setup_tiles(v,QUAD); }
static int setup_translate(Vertex *v) { return setup_tiles(v,TRANSLATE); }

static int setup_large(Vertex *v) {
    float span=255.0f+probe_page/256.0f;
    v[0]=(Vertex){0,0,1,0,0,1};
    v[1]=(Vertex){span,0,0,1,0,1};
    v[2]=(Vertex){0,span,0,0,1,1};
    return 3;
}

static int setup_sparse(Vertex *v) {
    int count=setup_tiles(v,PRODUCT);
    for (int i=0;i<256;i++) {
        unsigned bits=1u<<(i%23);
        unsigned edge=1u<<((probe_page+i/23)%10);
        v[3*i+1].r=bits32(0x3f800000u|bits);
        v[3*i+2].y=v[3*i].y+9+edge/256.0f;
    }
    return count;
}

static int setup_recip(Vertex *v) {
    int count=setup_tiles(v,AREA);
    for (int i=0;i<256;i++) {
        v[3*i+1].x=v[3*i].x+4+((probe_page*256+i)%2560)/256.0f;
        v[3*i+2].y=v[3*i].y+4+((probe_page/10)%2560)/256.0f;
    }
    return count;
}

static int setup_tile_origin(Vertex *v) {
    int count=setup_tiles(v,PRODUCT);
    for (int i=0;i<count;i++) {
        v[i].x+=(probe_page&15)-8.0f;
        v[i].y+=((probe_page>>4)&15)-8.0f;
        v[i].r=bits32(0x3f800000u+(i%3)*0x234567u);
    }
    return count;
}
