// Read individual texels and filtered colors.
#if defined(TEST_texture_ties)
    color=read_imagef(src,smp,(convert_float2(p)/256.0f+0.5f)*0.5f);
#elif defined(TEST_texture_uv_edges)
    float2 t=(uv+0.5f)*0.5f, e=(float2)(1.0f/65536,0);
    float4 mid=read_imagef(src,smp,t);
    color=(float4)(read_imagef(src,smp,t-e).y,mid.y,read_imagef(src,smp,t+e).y,mid.z);
#elif defined(TEST_texture_half) || defined(TEST_texture_r8) || defined(TEST_texture_r8_linear)
    float r=read_imagef(src,smp,uv).x;
    color=(float4)(r,r,r,1);
#elif defined(TEST_texture_manual)
    float2 t=uv*convert_float2(sz)-0.5f;
    int2 a=convert_int2(floor(t)), b=a+1;
    a=clamp(a,(int2)(0),sz-1); b=clamp(b,(int2)(0),sz-1);
    color=(float4)(read_imagef(src,a).x,read_imagef(src,(int2)(b.x,a.y)).x,
                   read_imagef(src,(int2)(a.x,b.y)).x,read_imagef(src,b).x);
#elif defined(TEST_wrap_repeat) || defined(TEST_wrap_mirror) || defined(TEST_wrap_border)
    color=read_imagef(src,smp,3.0f*uv-1.0f);
#elif defined(TEST_texture_linear) || defined(TEST_texture_nearest)
    color=read_imagef(src,smp,uv);
#elif defined(TEST_decode_fetch) || defined(TEST_decode_r8)
    color=read_imagef(src,(int2)(p.x&15,p.x>>4));
#elif defined(TEST_decode_linear) || defined(TEST_decode_nearest)
    float2 xy=(float2)(p.x&15,p.x>>4);
    color=read_imagef(src,smp,(xy+0.5f)/16.0f);
#elif defined(TEST_decode_half) || defined(TEST_decode_unorm16)
    color=read_imagef(src,p);
#elif defined(TEST_texture_uv_y)
    float2 t=(uv+0.5f)*0.5f, e=(float2)(0,1.0f/65536);
    color=(float4)(read_imagef(src,smp,t-e).z,read_imagef(src,smp,t).z,read_imagef(src,smp,t+e).z,t.y);
#elif defined(TEST_texture_weights)
    color=read_imagef(src,smp,0.25f+uv*0.5f);
#elif defined(TEST_texture_npot) || defined(TEST_texture_alpha)
    color=read_imagef(src,smp,uv);
#elif defined(TEST_dump_bilin_f16) || defined(TEST_dump_bilin_spread) || defined(TEST_dump_bilin_u8)
    float2 t=(float2)(0.25f+(i%4096)*0x1p-13f,(i/4096+0.5f)/sz.y);
    color=read_imagef(src,smp,t);
#elif defined(TEST_bilinear_axis_x)
    float f=i/65536.0f;
    color=read_imagef(src,smp,(0.5f+(float2)(f,0.5f))*0.5f);
#elif defined(TEST_bilinear_axis_y)
    float f=i/65536.0f;
    color=read_imagef(src,smp,(0.5f+(float2)(0.5f,f))*0.5f);
#elif defined(TEST_bilinear_diagonal)
    float f=i/65536.0f;
    color=read_imagef(src,smp,(0.5f+(float2)(f,f))*0.5f);
#elif defined(TEST_bilinear_cross)
    float f=i/65536.0f;
    color=read_imagef(src,smp,(0.5f+(float2)(f,1.0f-f))*0.5f);
#else
#error Unknown texture probe
#endif
    write_imagef(dst,p,color);
}
