// Read reciprocals of positive and negative inputs.
#if defined(TEST_recip_mantissa)
    float x=as_float(0x3f800000u+((page&127u)<<16)+i);
    float r=1.0f/x;
    color=(float4)(x,r,1.0f/(-x),fma(r,x,-1.0f));
#elif defined(TEST_recip_powers)
    float x=as_float(((uint)(1+p.y%254)<<23)+(uint)p.x-128u);
    float r=1.0f/x;
    color=(float4)(x,r,1.0f/(-x),fma(r,x,-1.0f));
#elif defined(TEST_recip_tiny)
    float x=as_float((page<<16)+i);
    float r=1.0f/x;
    color=(float4)(x,r,1.0f/(-x),fma(r,x,-1.0f));
#else
#error Unknown reciprocal probe
#endif
    write_imagef(dst,p,color);
}
