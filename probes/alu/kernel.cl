// Record arithmetic results for float inputs, including zeros and NaNs.
#if defined(TEST_alu)
    uint m=(i%16384)*512u;
    float x=as_float(0x3f800000u+m), y=as_float(0x40000000u+m);
    switch (p.y/64) {
    case 0: color=(float4)(sqrt(x),rsqrt(x),1.0f/x,sin(x)); break;
    case 1: color=(float4)(cos(x),exp2(x),log2(x),tan(x)); break;
    case 2: color=(float4)(atan(x),atan2(x,y),pow(x,y),exp(x)); break;
    default: color=(float4)(log(x),fma(x,y,x),x*y+x,floor(x*1000));
    }
#elif defined(TEST_denorm)
    float x=as_float((i+1)*127u), n=as_float(0x00800000u+i);
    color=(float4)(x,x*16777216.0f,n*0.5f,n-as_float(0x00800000u));
#elif defined(TEST_div_const)
    float x=as_float(0x3f800000u+i*127u);
    color=(float4)(x/7,x*(1.0f/7),x/(width-249),x);
#elif defined(TEST_fma_cancel)
    float x=1+i/16777216.0f, y=2-x;
    volatile float prod=x*y;
    color=(float4)(fma(x,y,-1.0f),prod-1,x*y-1,x);
#elif defined(TEST_mul_low_bits)
    float x=as_float(0x3f800000u+p.x), y=as_float(0x3fffffffu-p.y);
    color=(float4)(x,y,x*y,y*x);
#elif defined(TEST_mul_carry)
    float x=as_float(0x3fb50000u+i),y=as_float(0x3fb504f3u);
    color=(float4)(x,y,x*y,x*(-y));
#elif defined(TEST_mul_scale)
    float x=as_float(((p.y%254+1)<<23)|(p.x<<15)), y=as_float(0x3f000001u+p.x*32767u);
    color=(float4)(x,y,x*y,y*x);
#elif defined(TEST_add_order)
    float x=as_float(0x3f800000u+i*127u),y=-1.0f,z=as_float(0x33800000u+p.y*32768u);
    color=(float4)((x+y)+z,x+(y+z),(x+z)+y,x);
#elif defined(TEST_constant_order)
    float x=as_float(0x3f800000u+i),y=-as_float(0x3f800000u+p.x);
    color=(float4)((x+0x1p-24f)+y,(x+y)+0x1p-24f,x+(y+0x1p-24f),x);
#elif defined(TEST_dot4_order)
    float4 a=(float4)(p.x+1,p.y+1,-p.x-1,-p.y-1), b=(float4)(1.0000001f,.33333334f,1,.33333331f);
    color=(float4)(dot(a,b),dot(a.yxwz,b.yxwz),dot(a.xzyw,b.xzyw),dot(a.wzyx,b.wzyx));
#elif defined(TEST_divide_pairs)
    float a=as_float(0x3f800000u+p.x*32767u),b=as_float(0x3f800000u+p.y*32767u);
    color=(float4)(a,b,a/b,b/a);
#elif defined(TEST_subnormal_edges)
    float a=as_float(0x007f8000u+i);
    color=(float4)(a,a*.5f,a*2,-a);
#elif defined(TEST_signed_zero)
    float a=as_float(((uint)p.x&1u)<<31),b=as_float(((uint)p.y&1u)<<31);
    color=(float4)(a+b,a*b,1.0f/a,atan2(a,-1.0f));
#elif defined(TEST_nonfinite)
    float a=as_float(0x7f800000u|(((uint)i&1u)<<31)|(i>>1));
    color=(float4)(a,a+1.0f,a*0,sqrt(a));
#elif defined(TEST_minmax_special)
    float a=as_float(((i&2)?0x7fc00000u:0u)|(i>>2)|(((uint)i&1u)<<31));
    float b=(i&4) ? (p.y-128)/128.0f : as_float(((uint)p.y&1u)<<31);
    color=(float4)(fmin(a,b),fmin(b,a),fmax(a,b),fmax(b,a));
#elif defined(TEST_float_to_int)
    float x=(i-32768)/256.0f;
    color=(float4)(x,trunc(x),rint(x),floor(x));
#else
#error Unknown alu probe
#endif
    write_imagef(dst,p,color);
}
