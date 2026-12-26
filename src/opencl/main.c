// Run the selected OpenCL kernel and write its unmodified result bytes.
#include "cl_common.h"
#include "util.h"

typedef struct {
    const char *name, *description, *type, *columns, *source;
    size_t count, stride;
} Capture;
static const Capture instructions[]={
#include "ptx/cases.inc"
};

static void capture(const Capture *test, const char *out) {
    CLProbe p=open_probe(test->source,1);
    size_t size = test->count*test->stride;
    cl_int err;
    cl_mem result = clCreateBuffer(p.context, CL_MEM_WRITE_ONLY, size, NULL, &err);
    CHECK(err);
    CHECK(clSetKernelArg(p.kernel, 0, sizeof(result), &result));
    CHECK(clEnqueueNDRangeKernel(p.queue, p.kernel, 1, NULL, &test->count, NULL, 0, NULL, NULL));
    void *data = malloc(size);
    if (!data) exit(1);
    CHECK(clEnqueueReadBuffer(p.queue, result, CL_TRUE, 0, size, data, 0, NULL, NULL));
    save(out,data,size);
    describe_output(out,"opencl","ptx",test->name,test->type,test->columns,test->count,1,NULL,NULL,-1);
    free(data);
    CHECK(clReleaseMemObject(result));
    close_probe(p);
}

int main(int argc, char **argv) {
    int list=argc==2 && !strcmp(argv[1],"--list");
    if (!list && argc!=3) die("usage: xvgpu --api opencl --test NAME --out FILE");
    const char *page=getenv("XVGPU_PAGE");
    for (size_t i=0;i<sizeof(instructions)/sizeof(*instructions);i++) {
        const Capture *p=&instructions[i];
        if (list) printf("ptx\t%s\t%s\n",p->name,p->description);
        else if (!strcmp(argv[1],p->name)) {
            if (page) die("PTX instruction sweeps use fixed inputs");
            capture(p,argv[2]);
            return 0;
        }
    }
    if (list) { list_tests(API_OPENCL); return 0; }
    const Probe *p=find_test(argv[1]);
    if (!p || !supported(p,API_OPENCL)) die("unsupported: OpenCL probe %s",argv[1]);
    if (page) {
        if (!p->paged) die("--page is not supported by %s",p->name);
        char *end;
        unsigned long n=strtoul(page,&end,10);
        if (end==page || *end || n>65535) die("invalid input page");
        probe_page=(unsigned)n;
    }
    if (!strcmp(p->name,"dump_unorm")) dump_unorm(argv[2]);
    else portable(p,argv[2]);
    return 0;
}
