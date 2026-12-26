// Run half-precision arithmetic and sums.
#if defined(TEST_half_boundaries)
    ushort h=i%31744, n=h+1;
    float a=vload_half(0,(private half*)&h);
    float b=h==31743 ? 65536.0f : vload_half(0,(private half*)&n);
    float m=(a+b)*0.5f;
    color=(float4)(as_float(as_uint(m)-1),m,as_float(as_uint(m)+1),-m);
    color=convert_float4(convert_half4_rte(color));
#elif defined(TEST_half_div)
    half a=convert_half((p.x+1)/128.0f), b=convert_half((p.y+3)/256.0f);
    rounded[i]=(half2)(a/b,(half)1/b);
    half2 q=rounded[i];
    color=(float4)(q.x,a*q.y,convert_float(a)/convert_float(b),q.y);
#elif defined(TEST_half_dot)
    half2 a=convert_half2((convert_float2(p)+1)/256), b=convert_half2((float2)(0.3333f,-0.812f));
    volatile half2 m=a*b;
    color=convert_float4((half4)(dot(a,b),fma(a.x,b.x,m.y),fma(a.y,b.y,m.x),m.x+m.y));
#elif defined(TEST_half_fma)
    half a=convert_half(1+p.x/1024.0f), b=convert_half(1-p.y/1024.0f);
    volatile half prod=a*b;
    color=convert_float4((half4)(fma(a,b,(half)-1),prod-(half)1,a*b-(half)1,prod));
#elif defined(TEST_half_sfu)
    half x=convert_half((i+1)/8192.0f);
    rounded[i]=(half2)((half)1/x,rsqrt(x));
    color=convert_float4((half4)(rounded[i],exp2(x),log2(x)));
#elif defined(TEST_half_sqrt)
    half x=as_half((ushort)(i%31743+1));
    rounded[i]=(half2)(sqrt(x),rsqrt(x));
    half2 roots=rounded[i];
    rounded[i]=(half2)(roots.x,(half)1/roots.y);
    color=(float4)(convert_float2(rounded[i]),sqrt(convert_float(x)),x);
#elif defined(TEST_reduce) || defined(TEST_reduce2)
    const half w[16]={.004f,.011f,.027f,.055f,.094f,.135f,.165f,.171f,.150f,.111f,.069f,.036f,.016f,.006f,.002f,.0005f};
    half f=0, r=0, t[16];
#if defined(TEST_reduce)
    for (int j=0;j<16;j++) {
        half a=convert_half((p.x+j*7)&15);
        f+=w[j]*a; t[j]=w[j]*a;
    }
    for (int j=15;j>=0;j--) r+=w[j]*convert_half((p.x+j*7)&15);
    for (int s=8;s;s/=2) for(int j=0;j<s;j++) t[j]=t[2*j]+t[2*j+1];
    color=(float4)(f,r,t[0],1);
#else
    half auto_sum=0;
    for (int j=0;j<16;j++) {
        half a=convert_half(((p.x+1)*(j*13+7)+p.y*31)&255)*convert_half(1.0f/255);
        f=fma(w[j],a,f);
        volatile half prod=w[j]*a;
        r+=prod;
        auto_sum+=w[j]*a;
    }
    color=(float4)(f,r,auto_sum,1);
#endif
#elif defined(TEST_reduce3)
    half inv=convert_half(1.0f/255);
    half a=convert_half((p.x*7+3)&255)*inv, b=convert_half((p.y*11+5)&255)*inv;
    half c=convert_half((p.x*13+p.y*17)&255)*inv, d=convert_half((p.x*5+p.y*3+1)&255)*inv;
    color=(float4)(a*b+c*d,a,b,c);

#elif defined(TEST_half_div_grid)
    half a=as_half((ushort)i),b=as_half((ushort)(0x3c00u+page));
    volatile half value=a/b;
    color=(float4)(a,b,value,(float)i);
#elif defined(TEST_half_rcp_grid)
    half a=as_half((ushort)i),b=as_half((ushort)(0x3c00u+page));
    volatile half value=(half)1/a;
    color=(float4)(a,b,value,(float)i);
#elif defined(TEST_half_sqrt_grid)
    half a=as_half((ushort)i),b=as_half((ushort)(0x3c00u+page));
    volatile half value=sqrt(a);
    color=(float4)(a,b,value,(float)i);
#elif defined(TEST_half_product_grid)
    half a=as_half((ushort)i),b=as_half((ushort)(0x3c00u+page));
    volatile half value=a*b;
    color=(float4)(a,b,value,(float)i);
#elif defined(TEST_half_fma_grid)
    half a=as_half((ushort)i),b=as_half((ushort)(0x3c00u+page));
    volatile half value=fma(a,b,(half)-1);
    color=(float4)(a,b,value,(float)i);
#else
#error Unknown precision probe
#endif
    write_imagef(dst,p,color);
}
