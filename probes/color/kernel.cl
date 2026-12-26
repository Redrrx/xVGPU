// Write color ramps near rounding limits.
#if defined(TEST_store_unorm)
    uint bits=as_uint((i>>4)/4096.0f);
    color=(float4)(i/65535.0f,as_float(max(bits,1u)-1u),as_float(bits+1u),((i>>4)%255+0.5f)/255);
#elif defined(TEST_store_half)
    ushort h=i%31743, n=h+1;
    float a=vload_half(0,(private half*)&h);
    float b=h==31743 ? 65536.0f : vload_half(0,(private half*)&n);
    float m=(a+b)*0.5f;
    color=(float4)(as_float(as_uint(m)-1),m,as_float(as_uint(m)+1),-m);
#elif defined(TEST_alpha_divide)
    float2 v=convert_float2(p)/255.0f;
    float a=fmax(v.y,1.0f/255.0f);
    color=(float4)(v.x,a,v.x/a,(1.0f-v.x)/a);
#elif defined(TEST_encode_half_subnormal)
    float v=as_float(0x387f8000u+i);
    color=(float4)(v,-v,v*.5f,2.0f*v);
#elif defined(TEST_ramp_plain)
    float v=(p.x+.5f)/256;
    color=(float4)(v,v,v,1);
#elif defined(TEST_ramp_alpha)
    float2 q=(convert_float2(p)+.5f)/256;
    color=(float4)(q.xxx,q.y);
#elif defined(TEST_float_clamp)
    float v=(i-16384)/32768.0f;
    color=(float4)(v,-v,1-v,v*2);
#elif defined(TEST_store_midpoints)
    float t=(min(p.x,254)+.5f)/255;
    uint u=as_uint(t);
    color=(float4)(as_float(u-1),t,as_float(u+1),as_float(u+p.y-128u));
#else
#error Unknown color probe
#endif
    write_imagef(dst,p,color);
}
