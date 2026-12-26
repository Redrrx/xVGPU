// Select the OpenCL device, build the kernel and save its output.
#pragma once
#define CL_TARGET_OPENCL_VERSION 120
#include <CL/cl.h>
#include <CL/cl_ext.h>
#include "record.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tests.h"

void dump_unorm(const char *out);
void portable(const Probe *test, const char *out);

#define CHECK(call) do { cl_int status = (call); if (status != CL_SUCCESS) { \
    fprintf(stderr, "%s: OpenCL error %d\n", #call, status); exit(1); } } while (0)

typedef struct {
    cl_device_id device;
    cl_context context;
    cl_command_queue queue;
    cl_kernel kernel;
} CLProbe;

static inline CLProbe open_device(int ptx) {
    cl_uint count;
    CHECK(clGetPlatformIDs(0, NULL, &count));
    cl_platform_id platforms[count];
    CHECK(clGetPlatformIDs(count, platforms, NULL));
    cl_device_id device = NULL;
    const char *vendor = ptx ? "NVIDIA" : getenv("XVGPU_CL_VENDOR");
    for (cl_uint i=0; i<count && !device; i++) {
        char platform[256];
        CHECK(clGetPlatformInfo(platforms[i],CL_PLATFORM_NAME,sizeof(platform),platform,NULL));
        if (vendor && !strstr(platform,vendor)) continue;
        cl_uint n=0;
        cl_int status=clGetDeviceIDs(platforms[i],CL_DEVICE_TYPE_GPU,0,NULL,&n);
        if (status==CL_DEVICE_NOT_FOUND) continue;
        CHECK(status);
        cl_device_id ids[n];
        CHECK(clGetDeviceIDs(platforms[i],CL_DEVICE_TYPE_GPU,n,ids,NULL));
        for (cl_uint j=0;j<n;j++) {
            cl_device_id id=ids[j];
            char name[256],driver[256],pci[48];
            cl_uint vid;
            cl_device_type type;
            CHECK(clGetDeviceInfo(id,CL_DEVICE_TYPE,sizeof(type),&type,NULL));
            CHECK(clGetDeviceInfo(id,CL_DEVICE_VENDOR_ID,sizeof(vid),&vid,NULL));
            if (!(type & CL_DEVICE_TYPE_GPU) || (type & CL_DEVICE_TYPE_CPU) || (ptx && vid!=0x10de)) continue;
            cl_device_pci_bus_info_khr bus;
            if (clGetDeviceInfo(id,CL_DEVICE_PCI_BUS_INFO_KHR,sizeof(bus),&bus,NULL)!=CL_SUCCESS) {
                cl_uint slot;
                if (vid!=0x10de || clGetDeviceInfo(id,0x4008,sizeof(bus.pci_bus),&bus.pci_bus,NULL)!=CL_SUCCESS ||
                    clGetDeviceInfo(id,0x4009,sizeof(slot),&slot,NULL)!=CL_SUCCESS) continue;
                bus.pci_domain=0; bus.pci_device=(slot>>3)&31; bus.pci_function=slot&7;
            }
            snprintf(pci,sizeof(pci),"%04x:%02x:%02x.%x",bus.pci_domain,bus.pci_bus,bus.pci_device,bus.pci_function);
            CHECK(clGetDeviceInfo(id,CL_DEVICE_NAME,sizeof(name),name,NULL));
            CHECK(clGetDeviceInfo(id,CL_DRIVER_VERSION,sizeof(driver),driver,NULL));
            if (physical_gpu(name,driver,pci,vid,0)) { device=id; break; }
        }
    }
    if (!device) { fprintf(stderr,"No matching physical OpenCL GPU on %s\n",vendor ? vendor : "Linux PCI"); exit(1); }
    cl_int err;
    CLProbe p = {.device=device};
    p.context = clCreateContext(NULL, 1, &device, NULL, NULL, &err);
    CHECK(err);
    p.queue = clCreateCommandQueue(p.context, device, 0, &err);
    CHECK(err);
    return p;
}

static inline CLProbe build_probe(const char *source, size_t length, int ptx, const char *options, int fp16) {
    CLProbe p = open_device(ptx);
    cl_device_id device = p.device;
    if (fp16) {
        size_t bytes;
        CHECK(clGetDeviceInfo(device, CL_DEVICE_EXTENSIONS, 0, NULL, &bytes));
        char *extensions = malloc(bytes);
        if (!extensions) exit(1);
        CHECK(clGetDeviceInfo(device, CL_DEVICE_EXTENSIONS, bytes, extensions, NULL));
        if (!strstr(extensions, "cl_khr_fp16")) {
            fprintf(stderr, "unsupported: cl_khr_fp16\n");
            exit(1);
        }
        free(extensions);
    }
    cl_int err;
    cl_program program = clCreateProgramWithSource(p.context, 1, &source, &length, &err);
    CHECK(err);
    err = clBuildProgram(program, 1, &device, options, NULL, NULL);
    if (err != CL_SUCCESS) {
        size_t size;
        CHECK(clGetProgramBuildInfo(program, device, CL_PROGRAM_BUILD_LOG, 0, NULL, &size));
        char *log = malloc(size);
        if (!log) exit(1);
        CHECK(clGetProgramBuildInfo(program, device, CL_PROGRAM_BUILD_LOG, size, log, NULL));
        fprintf(stderr, "%s\n", log);
        free(log);
        CHECK(err);
    }
    p.kernel = clCreateKernel(program, "probe", &err);
    CHECK(err);
    CHECK(clReleaseProgram(program));
    return p;
}

static inline CLProbe open_probe(const char *source, int ptx) {
    return build_probe(source, strlen(source), ptx, "-cl-std=CL1.2", 0);
}

static void close_probe(CLProbe p) {
    if (p.kernel) CHECK(clReleaseKernel(p.kernel));
    CHECK(clReleaseCommandQueue(p.queue));
    CHECK(clReleaseContext(p.context));
}

static void save(const char *file, const void *data, size_t size) {
    FILE *fp = fopen(file, "wb");
    if (!fp || fwrite(data, 1, size, fp) != size || fclose(fp)) { perror(file); exit(1); }
    fprintf(stderr, "%zu bytes -> %s\n", size, file);
}
