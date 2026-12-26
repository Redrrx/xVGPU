// Record both factors, the product and the leftover fraction.
#if defined(TEST_mul_pair_grid)
    uint j=(page<<16)|i;
    float x=as_float(0x3f800000u+(j&65535u)*127u), y=as_float(0x3f800000u+(j>>16)*127u);
    volatile float t=x*y;
    color=(float4)(x,y,t,fma(x,y,-t));
#elif defined(TEST_mul_single_bits)
    float x=as_float(0x3f800000u|(1u<<(p.x%23))|(1u<<(page%23))), y=as_float(0x3f800000u|(1u<<(p.y%23)));
    volatile float t=x*y;
    color=(float4)(x,y,t,fma(x,y,-t));
#elif defined(TEST_mul_carry_chain)
    uint mask=(1u<<(p.y%24))-1u;
    float x=as_float(0x3f800000u|mask),y=as_float((0x3f800000u+p.x+page*256u)|((uint)(p.y&1)<<31));
    volatile float t=x*y;
    color=(float4)(x,y,t,fma(x,y,-t));
#elif defined(TEST_mul_exponent_pairs)
    float x=as_float(((uint)p.x<<23)|page),y=as_float(((uint)p.y<<23)|(page<<7));
    volatile float t=x*y;
    color=(float4)(x,y,t,fma(x,y,-t));
#else
#error Unknown multiplier probe
#endif
    write_imagef(dst,p,color);
}
