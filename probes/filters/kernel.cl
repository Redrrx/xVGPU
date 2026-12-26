// Read filtered colors and weighted sums.
#if defined(TEST_blur_linear) || defined(TEST_blur_nearest)
    float k[5]={0.0625f,0.25f,0.375f,0.25f,0.0625f};
    color=0;
    for (int x=-2;x<=2;x++) for (int y=-2;y<=2;y++)
        color+=k[x+2]*k[y+2]*read_imagef(src,smp,uv+(float2)(x,y)/convert_float2(sz));
#elif defined(TEST_blur16) || defined(TEST_blur16_isolate) || defined(TEST_blur16_ramp)
    half sum=0;
    for (int j=0;j<16;j++) {
        float r=read_imagef(src,smp,uv+(float2)((j-7.5f)/sz.x,0)).x;
        sum=fma(convert_half(r),convert_half(weights[j]),sum);
    }
    color=(float4)((float3)(convert_float(sum)),1);
#elif defined(TEST_filter_impulse) || defined(TEST_filter_alpha)
    color=read_imagef(src,smp,uv);
#elif defined(TEST_filter_taps)
    float2 dx=(float2)(1.0f/sz.x,0);
    color=(float4)(read_imagef(src,smp,uv-1.5f*dx).x,read_imagef(src,smp,uv-0.5f*dx).x,
                   read_imagef(src,smp,uv+0.5f*dx).x,read_imagef(src,smp,uv+1.5f*dx).x);
#else
#error Unknown filters probe
#endif
    write_imagef(dst,p,color);
}
