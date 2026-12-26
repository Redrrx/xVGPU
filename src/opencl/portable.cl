// Measure the same inputs and output channels as the graphics shaders.
#if HALF_MATH
#pragma OPENCL EXTENSION cl_khr_fp16 : enable
#endif

#if IMAGE
#if defined(TEST_wrap_repeat)
#define ADDRESS CLK_ADDRESS_REPEAT
#elif defined(TEST_wrap_mirror)
#define ADDRESS CLK_ADDRESS_MIRRORED_REPEAT
#elif defined(TEST_wrap_border)
#define ADDRESS CLK_ADDRESS_CLAMP
#else
#define ADDRESS CLK_ADDRESS_CLAMP_TO_EDGE
#endif
#if defined(TEST_decode_nearest) || defined(TEST_texture_nearest) || defined(TEST_texture_r8) || defined(TEST_blur_nearest) || defined(TEST_wrap_repeat) || defined(TEST_wrap_mirror) || defined(TEST_wrap_border)
#define FILTER CLK_FILTER_NEAREST
#else
#define FILTER CLK_FILTER_LINEAR
#endif
constant sampler_t smp=CLK_NORMALIZED_COORDS_TRUE|ADDRESS|FILTER;
#endif

kernel void probe(write_only image2d_t dst, float width
#if IMAGE
    ,read_only image2d_t src
#if defined(TEST_blur16) || defined(TEST_blur16_isolate) || defined(TEST_blur16_ramp)
    ,constant float *weights
#endif
#elif SAVE_HALF
    ,volatile global half2 *rounded
#endif
) {
    int2 p=(int2)(get_global_id(0),get_global_id(1));
    int i=256*p.y+p.x;
    float4 color;
#if IMAGE
    float2 uv=(convert_float2(p)+0.5f)/256.0f;
    int2 sz=get_image_dim(src);
#endif
