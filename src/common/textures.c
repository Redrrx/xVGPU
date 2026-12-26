// Give every API the same source texels and blur weights.
#include "tests.h"
#include "util.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

const float blur_taps[16] = {
    .005f,.011f,.022f,.044f,.070f,.096f,.118f,.134f,
    .134f,.118f,.096f,.070f,.044f,.022f,.011f,.005f,
};

#include "packed/inputs.inc"

const float *tap_values(int mode) {
    static const float increasing[16]={1/128.f,2/128.f,3/128.f,4/128.f,5/128.f,6/128.f,7/128.f,8/128.f,
        9/128.f,10/128.f,11/128.f,12/128.f,13/128.f,14/128.f,15/128.f,16/128.f};
    static float impulse[16];
    if (mode==2) return increasing;
    if (mode==3) {
        memset(impulse,0,sizeof(impulse));
        impulse[probe_page%16]=1;
        return impulse;
    }
    return blur_taps;
}
Texture make_texture(const Probe *p, int n, const char *file) {
    const RenderConfig *c = &p->draw;
    if (c->image) return special_texture(c,n,file);
    if (c->source_pass) return (Texture){256,256,NULL};
    if (!strcmp(p->name,"dump_unorm")) {
        float *ramp = malloc(65536*sizeof(float));
        if (!ramp) die("cannot allocate ramp");
        for (int i=0; i<65536; i++) ramp[i] = (float)i/65535;
        return (Texture){256,256,ramp};
    }
    if (p->red_only) {
        int rows = c->height == 16 ? 1 : 16;
        uint16_t *pair = malloc(2*rows*sizeof(*pair));
        if (!pair) die("cannot allocate edge texture");
        if (c->tex_r8) memcpy(pair,(uint8_t[]){0,255},2);
        else if (rows == 1) memcpy(pair,(uint16_t[]){0x3155,0x3955},4);
        else for (int i = 0; i < rows; i++) {
            pair[2*i] = 0x3c00;
            pair[2*i+1] = (15+i)<<10;
        }
        return (Texture){2,rows,pair};
    }
    int bpp=c->tex_r8?1:(c->tex_half || c->tex_u16)?2:4;
    uint8_t *data = malloc(n*n*bpp);
    if (!data) die("cannot allocate texture");
    if (c->tagged_levels) { memset(data,0,(size_t)n*n*4); return (Texture){n,n,data}; }
    if (c->source==SOURCE_DECODE) {
        for (int i=0;i<n*n;i++) {
            if (c->tex_u16 || c->tex_half) {
                uint16_t code=(uint16_t)i;
                memcpy(data+2*i,&code,sizeof(code));
            } else if (c->tex_r8) data[i]=(uint8_t)i;
            else {
                data[4*i]=(uint8_t)i;
                data[4*i+1]=(uint8_t)(255-i);
                data[4*i+2]=(uint8_t)(73*i);
                data[4*i+3]=(uint8_t)(151*i);
            }
        }
        return (Texture){n,n,data};
    }
    if (c->source!=SOURCE_GRID) {
        for (int y=0;y<n;y++) for (int x=0;x<n;x++) {
            uint8_t *q=data+4*(y*n+x);
            if (c->source==SOURCE_IMPULSE && n==2) {
                for (int k=0;k<4;k++) q[k]=k==y*2+x ? 255 : 0;
            } else if (c->source==SOURCE_IMPULSE) {
                memset(q,(x==n/2 && y==n/2) ? 255 : 0,4);
            } else if (c->source==SOURCE_ALPHA) {
                q[0]=x<n/2 ? 255 : 0; q[1]=255-q[0]; q[2]=255*y/(n-1); q[3]=x<n/2 ? 0 : 255;
            } else if (c->source==SOURCE_STRIPES) {
                q[0]=(x%3)==0 ? 255 : 0; q[1]=(y%5)==0 ? 255 : 0;
                q[2]=(uint8_t)(x*61+y*13); q[3]=(x+y)%2 ? 255 : 128;
            } else {
                memset(q,(x+y)%2 ? 255 : 0,3); q[3]=255;
            }
        }
        return (Texture){n,n,data};
    }
    if (file) {
        size_t bytes = n * n * bpp;
        FILE *fp = fopen(file, "rb");
        if (!fp || fread(data, 1, bytes, fp) != bytes || fgetc(fp) != EOF || ferror(fp))
            die("expected %zu texture bytes in %s", bytes, file);
        fclose(fp);
    } else {
        int opaque = getenv("VGPU_TEX_OPAQUE") != NULL;
        for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) {
            int i = y * n + x;
            int gray = (x + y) * 255 / (2 * n - 2);
            if (c->tex_r8) data[i] = gray;
            else if (c->tex_half) {
                uint16_t bits = 0x2401 + (i * 97 % 6144);
                memcpy(data + i * 2, &bits, 2);
            } else {
                data[4*i] = p->fixed_size == 2 ? x*y*255 : x*255/(n-1);
                data[4*i+1] = p->fixed_size == 2 ? x*255 : y*255/(n-1);
                data[4*i+2] = p->fixed_size == 2 ? y*255 : gray;
                data[4*i+3] = opaque || ((x^y)&1) ? 255 : 128;
            }
        }
    }
    return (Texture){n,n,data};
}
