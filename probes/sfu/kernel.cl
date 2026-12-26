// Compute roots, reciprocals, powers, logarithms and angles.
#if defined(TEST_atan_axes)
    float u=((i>>1)&16383)/1048576.0f;
    if (i&1) u=-u;
    color=(float4)(atan2(u,1.0f),atan2(u,-1.0f),atan2(1.0f,u),atan2(-1.0f,u));
#elif defined(TEST_atan2grid)
    float2 v=(convert_float2(p)-127.5f)/64;
    color=(float4)(atan2(v.y,v.x),v,1);
#elif defined(TEST_atansweep)
    float t=i/65535.0f;
    color=(float4)(atan(t),atan(1+8*t),atan2(t,1.0f),atan2(1.0f,t));
#elif defined(TEST_exp_range)
    float x=(i-32768)/512.0f, y=as_float(((p.y%254+1)<<23)|(p.x<<15));
    color=(float4)(exp2(x),log2(y),exp(x),pow(1.5f,x));
#elif defined(TEST_rcpd)
    float x=as_float(0x3f800000u+((uint)i<<7));
    color=(float4)(x,1.0f/x,-x,1.0f/(-x));
#elif defined(TEST_trig_range)
    float x=(i-32768)/32.0f;
    color=(float4)(sin(x),cos(x),tan(x),x);
#elif defined(TEST_usqrt)
    float u=width/256;
    color=(float4)(sqrt(u+1),rsqrt(u+2),1.0f/(u+3),acos(u*0.25f));
#elif defined(TEST_pow_range)
    float x=(p.x+1)/128.0f,y=(p.y-128)/16.0f;
    color=(float4)(x,y,pow(x,y),pow(x,-y));
#elif defined(TEST_trig_reduction)
    float x=as_float(((110+p.y%65)<<23)|(p.x<<15));
    color=(float4)(x,sin(x),cos(x),tan(x));
#elif defined(TEST_trig_quadrants)
    float t=(p.y+1)*1.5707963267948966f,x=as_float(as_uint(t)+p.x-128u);
    color=(float4)(x,sin(x),cos(x),tan(x));
#elif defined(TEST_inverse_trig)
    float x=i/32768.0f-1.0f;
    color=(float4)(x,asin(x),acos(x),atan(x));
#elif defined(TEST_log_octaves)
    float x=as_float(((p.y%254+1)<<23)|(p.x<<15));
    color=(float4)(x,log2(x),log(x),sqrt(x));
#elif defined(TEST_exp_steps)
    float x=(p.y-128)+(p.x-128)/65536.0f;
    color=(float4)(x,exp2(x),exp(x),exp2(-x));
#elif defined(TEST_root_octaves)
    float x=as_float(0x3f800000u+((uint)i<<8));
    color=(float4)(x,sqrt(x),rsqrt(x),1.0f/x);
#elif defined(TEST_angle_seam)
    float2 d=convert_float2(p)-128.0f;
    color=(float4)(d,atan2(d.y,d.x),length(d));
#else
#error Unknown sfu probe
#endif
    write_imagef(dst,p,color);
}
