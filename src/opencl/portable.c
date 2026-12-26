// Run a shared arithmetic or image probe as an OpenCL kernel.
#include "cl_common.h"
#include "util.h"
#include <math.h>

static cl_mem make_image(CLProbe p, cl_channel_order order, cl_channel_type type, size_t w, size_t h, void *data) {
    cl_image_format fmt = {order,type};
    cl_image_desc desc = {.image_type=CL_MEM_OBJECT_IMAGE2D,.image_width=w,.image_height=h};
    cl_int err;
    cl_mem image = clCreateImage(p.context,data ? CL_MEM_READ_ONLY|CL_MEM_COPY_HOST_PTR : CL_MEM_WRITE_ONLY,
                                 &fmt,&desc,data,&err);
    CHECK(err);
    return image;
}

static void clear_steps(CLProbe p, cl_mem image) {
    const size_t region[3]={16,1,1};
    for (int k=0; k<4096; k++) {
        size_t origin[3]={(k%16)*16,k/16,0};
        float v=k/4096.0f;
        float color[4]={v,nextafterf(v,-1),nextafterf(v,1),(k%255+.5f)/255};
        CHECK(clEnqueueFillImage(p.queue,image,color,origin,region,0,NULL,NULL));
    }
}

static CLProbe prepare(const Probe *test, int save_half) {
    if (test->draw.clear_sweep) return open_device(0);
    size_t length;
    char path[128];
    snprintf(path,sizeof(path),"kernels/%s.cl",test->group);
    char *source=(char *)read_file(path,&length);
    if (!source) die("cannot open %s",path);
    char options[160];
    int fp16 = test->needs_half || !strcmp(test->name,"half_boundaries") || !strncmp(test->name,"reduce",6);
    snprintf(options,sizeof(options),"-cl-std=CL1.2 -DTEST_%s -DIMAGE=%d -DHALF_MATH=%d -DSAVE_HALF=%d -Dpage=%uu",
             test->name,test->path==TEXTURE,fp16,save_half,probe_page);
    CLProbe p=build_probe(source,length,0,options,fp16);
    free(source);
    return p;
}

void portable(const Probe *test, const char *out) {
    const RenderConfig *c=&test->draw;
    int save_half=!strcmp(test->name,"half_div") || !strcmp(test->name,"half_sqrt") || !strcmp(test->name,"half_sfu");
    CLProbe p=prepare(test,save_half);
    cl_channel_type type = c->format==FMT_FLOAT ? CL_FLOAT : c->format==FMT_HALF ? CL_HALF_FLOAT : CL_UNORM_INT8;
    int height=c->height ? c->height : 256;
    Texture t={0};
    cl_mem image=make_image(p,test->red_only ? CL_R : CL_RGBA,type,256,height,NULL),src=NULL,weights=NULL;
    if (p.kernel) {
        CHECK(clSetKernelArg(p.kernel,0,sizeof(image),&image));
        float width=256;
        CHECK(clSetKernelArg(p.kernel,1,sizeof(width),&width));
    }
    if (test->path==TEXTURE) {
        t=make_texture(test,test->fixed_size ? test->fixed_size : 8,NULL);
        src=make_image(p,c->tex_r8 || c->tex_half || c->tex_u16 ? CL_R : CL_RGBA,
                       c->tex_half ? CL_HALF_FLOAT : c->tex_u16 ? CL_UNORM_INT16 : CL_UNORM_INT8,t.width,t.height,t.data);
        CHECK(clSetKernelArg(p.kernel,2,sizeof(src),&src));
        if (c->blur_weights) {
            cl_int err;
            weights=clCreateBuffer(p.context,CL_MEM_READ_ONLY|CL_MEM_COPY_HOST_PTR,
                                   sizeof(blur_taps),(void *)tap_values(c->blur_weights),&err);
            CHECK(err);
            CHECK(clSetKernelArg(p.kernel,3,sizeof(weights),&weights));
        }
    } else if (save_half) {
        cl_int err;
        src=clCreateBuffer(p.context,CL_MEM_READ_WRITE,256*256*sizeof(cl_half2),NULL,&err);
        CHECK(err);
        CHECK(clSetKernelArg(p.kernel,2,sizeof(src),&src));
    }
    size_t origin[3]={0}, shape[3]={256,height,1};
    if (c->clear_sweep) clear_steps(p,image);
    else CHECK(clEnqueueNDRangeKernel(p.queue,p.kernel,2,NULL,shape,NULL,0,NULL,NULL));
    size_t bytes=256*height*pixel_size(c->format)/(test->red_only ? 4 : 1);
    void *pixels=malloc(bytes);
    if (!pixels) die("allocation failed");
    CHECK(clEnqueueReadImage(p.queue,image,CL_TRUE,origin,shape,0,0,pixels,0,NULL,NULL));
    save(out,pixels,bytes);
    describe_draw(out,test,c,&t,-1,"opencl");
    free(t.data);
    free(pixels);
    if (weights) CHECK(clReleaseMemObject(weights));
    if (src) CHECK(clReleaseMemObject(src));
    CHECK(clReleaseMemObject(image));
    close_probe(p);
}
