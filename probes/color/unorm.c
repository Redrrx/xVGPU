// Read the red bytes after storing a float ramp.
#include "cl_common.h"

void dump_unorm(const char *out) {
    CLProbe p = open_probe(
        "kernel void probe(write_only image2d_t img, global const float *v) {"
        " uint i=get_global_id(0); write_imagef(img,(int2)(i%256,i/256),(float4)(v[i],0,0,1)); }", 0);
    enum { N = 256*256 };
    float values[N];
    for (int i=0; i<N; i++) values[i] = (float)i/(N-1);
    cl_int err;
    cl_image_format fmt = {CL_RGBA, CL_UNORM_INT8};
    cl_image_desc desc = { .image_type=CL_MEM_OBJECT_IMAGE2D, .image_width=256, .image_height=256 };
    cl_mem img = clCreateImage(p.context, CL_MEM_WRITE_ONLY, &fmt, &desc, NULL, &err);
    CHECK(err);
    cl_mem inputs = clCreateBuffer(p.context, CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR, sizeof(values), values, &err);
    CHECK(err);
    CHECK(clSetKernelArg(p.kernel, 0, sizeof(img), &img));
    CHECK(clSetKernelArg(p.kernel, 1, sizeof(inputs), &inputs));
    size_t n=N, origin[3]={0}, region[3]={256,256,1};
    CHECK(clEnqueueNDRangeKernel(p.queue, p.kernel, 1, NULL, &n, NULL, 0, NULL, NULL));
    unsigned char *bytes = (unsigned char *)values;
    CHECK(clEnqueueReadImage(p.queue, img, CL_TRUE, origin, region, 0, 0, bytes, 0, NULL, NULL));
    for (int i=0; i<N; i++) bytes[i] = bytes[4*i];
    save(out, bytes, N);
    const Probe *test=find_test("dump_unorm");
    describe_draw(out,test,&test->draw,NULL,-1,"opencl");
    CHECK(clReleaseMemObject(inputs));
    CHECK(clReleaseMemObject(img));
    close_probe(p);
}
