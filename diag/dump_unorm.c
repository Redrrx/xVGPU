/* Probe NV exact fp32 -> UNORM8 store rounding. Kernel writes a known float
 * value to a write_only CL_UNORM_INT8 image; HW converts; read bytes back.
 * Sweep val across [0,1] finely to map every rounding boundary.
 * Writes out_unorm.u8 (one byte per sampled val). val[i] = i/(N-1). */
#define CL_TARGET_OPENCL_VERSION 120
#include <CL/cl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char *KSRC =
"__kernel void d(__write_only image2d_t img,__global float* V){\n"
" int i=get_global_id(0);\n"
" write_imagef(img,(int2)(i,0),(float4)(V[i],0.0f,0.0f,1.0f));\n}\n";
int main(void){
  int N=65536;
  float *V=malloc(N*4);
  for(int i=0;i<N;i++) V[i]=(float)i/(float)(N-1);
  cl_uint np=0; clGetPlatformIDs(0,0,&np); cl_platform_id ps[8]; clGetPlatformIDs(np<8?np:8,ps,0); cl_platform_id p=0;
  for(cl_uint i=0;i<np;i++){char nm[128]={0};clGetPlatformInfo(ps[i],CL_PLATFORM_NAME,128,nm,0);if(strstr(nm,"NVIDIA"))p=ps[i];}
  cl_device_id dv; clGetDeviceIDs(p,CL_DEVICE_TYPE_GPU,1,&dv,0);
  cl_int e; cl_context c=clCreateContext(0,1,&dv,0,0,&e);
  cl_command_queue q=clCreateCommandQueue(c,dv,0,&e);
  cl_program pr=clCreateProgramWithSource(c,1,&KSRC,0,&e);
  e=clBuildProgram(pr,1,&dv,"",0,0);
  if(e){char L[4096]={0};clGetProgramBuildInfo(pr,dv,CL_PROGRAM_BUILD_LOG,4096,L,0);printf("BUILD:%s\n",L);return 1;}
  cl_kernel k=clCreateKernel(pr,"d",&e);
  cl_image_format fmt={CL_RGBA,CL_UNORM_INT8};
  cl_image_desc desc; memset(&desc,0,sizeof desc);
  desc.image_type=CL_MEM_OBJECT_IMAGE2D; desc.image_width=N; desc.image_height=1;
  cl_mem img=clCreateImage(c,CL_MEM_WRITE_ONLY,&fmt,&desc,0,&e);
  if(e){printf("image err %d\n",e);return 1;}
  cl_mem bV=clCreateBuffer(c,CL_MEM_READ_ONLY|CL_MEM_COPY_HOST_PTR,N*4,V,&e);
  clSetKernelArg(k,0,sizeof img,&img);clSetKernelArg(k,1,sizeof bV,&bV);
  size_t g=N; clEnqueueNDRangeKernel(q,k,1,0,&g,0,0,0,0); clFinish(q);
  unsigned char *O=malloc(N*4);
  size_t orig[3]={0,0,0}, reg[3]={N,1,1};
  clEnqueueReadImage(q,img,CL_TRUE,orig,reg,0,0,O,0,0,0);
  unsigned char *X=malloc(N);
  for(int i=0;i<N;i++) X[i]=O[4*i];
  FILE *o=fopen("out_unorm.u8","wb"); fwrite(X,1,N,o); fclose(o);
  printf("dumped %d unorm bytes\n",N); return 0;
}
