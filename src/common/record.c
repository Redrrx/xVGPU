// Keep hardware identity and exact probe inputs next to each binary result.
#define _GNU_SOURCE
#include "record.h"
#include "util.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>

static char gpu[256], version[256], address[32];
static unsigned vendor_id, device_id;

static unsigned property(const char *pci, const char *field) {
    char path[160];
    snprintf(path,sizeof(path),"/sys/bus/pci/devices/%s/%s",pci,field);
    FILE *fp=fopen(path,"r");
    if (!fp) return UINT_MAX;
    unsigned value;
    int ok=fscanf(fp,"%x",&value);
    fclose(fp);
    return ok==1 ? value : UINT_MAX;
}

int physical_gpu(const char *name, const char *driver, const char *pci, unsigned vendor, unsigned device) {
    static const char *excluded[]={"llvmpipe","lavapipe","softpipe","swrast","swiftshader","software","virgl","virtio","virtualbox","vmware","gfxstream"};
    if (!name || !driver || !pci || strlen(pci)!=12 || strspn(pci,"0123456789abcdefABCDEF:.")!=12) return 0;
    for (unsigned i=0;i<sizeof(excluded)/sizeof(*excluded);i++)
        if (strcasestr(name,excluded[i]) || strcasestr(driver,excluded[i])) return 0;
    const char *wanted=getenv("XVGPU_PCI");
    if (wanted && strcasecmp(wanted,pci)) return 0;
    unsigned v=property(pci,"vendor"), d=property(pci,"device"), cls=property(pci,"class")>>16;
    if (v>65535 || d>65535 || (cls!=3 && cls!=0x12) || v==0x1af4 || v==0x15ad || v==0x80ee) return 0;
    if ((vendor && v!=vendor) || (device && d!=device)) return 0;
    if (*address && strcmp(address,pci)) die("device changed during capture");
    vendor_id=v; device_id=d;
    snprintf(gpu,sizeof(gpu),"%s",name);
    snprintf(version,sizeof(version),"%s",driver);
    snprintf(address,sizeof(address),"%s",pci);
    fprintf(stderr,"GPU %s %04x:%04x %s (%s)\n",address,v,d,gpu,version);
    return 1;
}

static void string(FILE *fp,const char *value) {
    fputc('"',fp);
    for (const unsigned char *s=(const unsigned char *)value;*s;s++) {
        if (*s=='"' || *s=='\\') fputc('\\',fp);
        if (*s<32) fprintf(fp,"\\u%04x",*s);
        else fputc(*s,fp);
    }
    fputc('"',fp);
}

static void binary(FILE *fp,const void *src,size_t bytes) {
    static const char digits[]="0123456789abcdef";
    const unsigned char *p=src;
    fputc('"',fp);
    for (size_t i=0;i<bytes;i++) {
        fputc(digits[p[i]>>4],fp);
        fputc(digits[p[i]&15],fp);
    }
    fputc('"',fp);
}

void describe_output(const char *path, const char *api, const char *group, const char *name,
                     const char *scalar, const char *columns, size_t width, size_t height,
                     const RenderConfig *c, const Texture *input, int sample) {
    if (!*address) die("hardware identity missing");
    char meta[PATH_MAX];
    if (snprintf(meta,sizeof(meta),"%s.json",path)>=(int)sizeof(meta)) die("output path too long");
    FILE *fp=fopen(meta,"w");
    if (!fp) die("cannot write %s",meta);
    fprintf(fp,"{\n  \"api\":\"%s\", \"group\":\"%s\", \"probe\":\"%s\",\n  \"gpu\":",api,group,name);
    string(fp,gpu);
    fputs(", \"driver\":",fp); string(fp,version);
    fprintf(fp,", \"pci\":\"%s\", \"vendor_id\":\"%04x\", \"device_id\":\"%04x\",\n",address,vendor_id,device_id);
    fprintf(fp,"  \"type\":\"%s\", \"byte_order\":\"%s\", \"width\":%zu, \"height\":%zu, \"columns\":",
            scalar,__BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__?"little":"big",width,height);
    string(fp,columns);
    fprintf(fp,",\n  \"page\":%u, \"msaa\":%d, \"sample\":%d",probe_page,c?c->msaa:0,sample);
    if (!strcmp(name,"alu"))
        fputs(", \"bands\":[\"sqrt rsqrt reciprocal sin\",\"cos exp2 log2 tan\",\"atan atan2 pow exp\",\"log fma mul_add floor\"]",fp);
    if (!strcmp(name,"gles_alu16"))
        fputs(", \"bands\":[\"mul add mul_add div\",\"reciprocal rsqrt sqrt dot\",\"length mix exp2 log2\"]",fp);
    if (c) {
        const char *attachment=c->read==READ_D16 ? "d16_unorm" : c->read==READ_D24 ? "d24_unorm_x8" :
            c->read==READ_D32 ? "d32f" : c->read==READ_STENCIL ? "s8" : targets[c->format].name;
        fprintf(fp,", \"target\":\"%s\"",attachment);
        if (c->shading_fraction) fprintf(fp,", \"min_sample_shading\":%g",c->shading_fraction);
        if (c->anisotropic) fprintf(fp,", \"anisotropy\":%d",c->aniso_limit ? c->aniso_limit : 4);
        if (c->read) fprintf(fp,", \"depth_bias_constant\":%g, \"depth_bias_slope\":%g",c->depth_constant,c->depth_slope);
        if (c->read==READ_STENCIL)
            fputs(", \"stencil_pass\":\"replace_128\", \"stencil_depth_fail\":\"increment_clamp\"",fp);
        if (c->fetch) {
            char raw[PATH_MAX];
            if (snprintf(raw,sizeof(raw),"%s.vertices",path)>=(int)sizeof(raw) ||
                write_raw_file(raw,c->fetch_words,(size_t)c->vert_count*16)) die("cannot save vertex words");
            fprintf(fp,", \"vertex_format\":\"%s\", \"vertex_stride\":16, \"vertex_count\":%d, \"input_suffix\":\".vertices\"",
                    fetch_names[c->fetch],c->vert_count);
        }
    }
    if (c && c->verts) {
        fprintf(fp,",\n  \"vertex_count\":%d, \"vertices_xy_rgba_f32_hex\":",c->vert_count);
        binary(fp,c->verts,c->vert_count*sizeof(Vertex));
        if (c->index_count) {
            fputs(", \"indices_u16_hex\":",fp); binary(fp,c->indices,c->index_count*sizeof(uint16_t));
        }
        if (c->use_xform) {
            fputs(", \"matrix_f32_hex\":",fp); binary(fp,c->vs_xform,sizeof(c->vs_xform));
        }
        if (c->ds_mode || !strcmp(group,"stencil")) fprintf(fp,", \"depth\":\"%s\"",c->read==READ_D16 ? "d16" : c->ds_d32?"d32s8":"d24s8");
        fputs(", \"shader\":",fp);
        if (!strcmp(api,"gles")) {
            char glsl[256];
            snprintf(glsl,sizeof(glsl),"%.*s.es",(int)strlen(c->frag_spv)-4,c->frag_spv);
            string(fp,glsl);
        } else string(fp,c->frag_spv);
        fputs(", \"clear_rgba_f32_hex\":",fp);
        binary(fp,&c->clear,sizeof(c->clear));
    }
    if (input && input->data && c) {
        const char *fmt=c->image ? image_names[c->image] : c->source_pass==3 ? "rgba16f" :
            c->tex_half?"r16f":c->tex_u16?"r16":c->tex_float?"r32f":c->tex_r8?"r8":c->tex_srgb?"srgb8_alpha8":"rgba8";
        fprintf(fp,",\n  \"texture\":{\"width\":%d,\"height\":%d,\"format\":\"%s\",\"levels\":%d,\"bytes_hex\":",
                input->width,input->height,fmt,c->mip_levels?c->mip_levels:1);
        if (c->source_pass) {
            char first[PATH_MAX];
            if (snprintf(first,sizeof(first),"%s.pass1",path)>=(int)sizeof(first) ||
                write_raw_file(first,input->data,(size_t)input->width*input->height*(c->source_pass==3?8:4))) die("cannot save first pass");
            fputs("null,\"input_suffix\":\".pass1\"",fp);
        } else binary(fp,input->data,texture_bytes(c,input->width,input->height));
        if (c->image==IMAGE_CUBE) fputs(",\"faces\":[\"+X\",\"-X\",\"+Y\",\"-Y\",\"+Z\",\"-Z\"]",fp);
        if (c->image==IMAGE_VOLUME) fputs(",\"slices\":8",fp);
        if (c->image>=IMAGE_BC1) fprintf(fp,",\"block_bytes\":%d",block_bytes(c->image));
        if (c->tagged_levels) fputs(",\"mip_tag_bytes\":[0,32,64,96,128,160,192]",fp);
        else if (c->mip_levels) fprintf(fp,",\"generation\":\"%s\"",!strcmp(api,"gles")?"glGenerateMipmap":"vkCmdBlitImage");
        fputc('}',fp);
        if (c->blur_weights) { fputs(",\"weights_f32_hex\":",fp); binary(fp,tap_values(c->blur_weights),sizeof(blur_taps)); }
    }
    fputs("\n}\n",fp);
    int error=ferror(fp);
    if (fclose(fp) || error) die("failed to finish %s",meta);
    fprintf(stderr,"%s: %zux%zu %s [%s]\n",path,width,height,scalar,columns);
}

void describe_draw(const char *path, const Probe *p, const RenderConfig *c, const Texture *input, int sample, const char *api) {
    const char *type=c->read==READ_D16 ? "u16" : c->read==READ_D24 ? "u32" :
        c->read==READ_D32 ? "f32" : c->read==READ_STENCIL ? "u8" : targets[c->format].scalar;
    const char *labels=c->format==FMT_BGRA8 ? "B G R A" : p->columns ? p->columns :
                       p->red_only ? "red" : targets[c->format].channels;
    describe_output(path,api,p->group,p->name,type,labels,c->width ? c->width : 256,
                    (c->height ? c->height : 256)*(p->bands ? p->bands : 1),c,input,sample);
}
