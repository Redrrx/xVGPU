// Build raw texture bytes or load them from a file.
static Texture special_texture(const RenderConfig *c, int n, const char *file) {
    size_t bytes=texture_bytes(c,n,n);
    if (file) {
        size_t got;
        void *src=read_file(file,&got);
        if (!src || got!=bytes) die("expected %zu bytes for %s",bytes,image_names[c->image]);
        return (Texture){n,n,src};
    }
    uint8_t *src=malloc(bytes);
    if (!src) die("cannot allocate image bytes");
    int step=block_bytes(c->image);
    unsigned count=(unsigned)(bytes/step);
    for (unsigned i=0;i<count;i++) {
        uint32_t k=probe_page*count+i;
        uint8_t *b=src+i*step;
        switch (c->image) {
        case IMAGE_CUBE:
        case IMAGE_VOLUME:
            b[0]=(uint8_t)(i%n*255/(n-1));
            b[1]=(uint8_t)(i/n%n*255/(n-1));
            b[2]=(uint8_t)(i/(n*n)*32);
            b[3]=(uint8_t)((i+i/n+i/(n*n))%2*255);
            break;
        case IMAGE_D16: {
            uint16_t u=(uint16_t)(k*257);
            memcpy(b,&u,2);
            break;
        }
        case IMAGE_D32: {
            float d=(float)(k&255)/255.0f;
            memcpy(b,&d,4);
            break;
        }
        default:
            if (c->image<IMAGE_BC1) {
                memcpy(b,&k,step);
                break;
            }
            for (int j=0;j<step;j+=4) {
                uint32_t word=(k+1)*(0x9e3779b9u+j*129u);
                memcpy(b+j,&word,4);
            }
            if (c->image==IMAGE_BC7 || c->image==IMAGE_BC7_SRGB) {
                unsigned mode=k%8;
                b[0]=(b[0] & (0xfeu<<mode)) | (1u<<mode);
            } else if (c->image==IMAGE_BC6H || c->image==IMAGE_BC6H_SFLOAT) {
                static const unsigned modes[]={0,1,2,6,10,14,18,22,26,30,3,7,11,15};
                b[0]=(b[0]&0xe0)|modes[k%14];
            }
        }
    }
    return (Texture){n,n,src};
}
