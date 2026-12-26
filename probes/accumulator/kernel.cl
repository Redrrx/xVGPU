// Add small terms to one and record the final sum.
#if defined(TEST_acc_steps)
    float delta=as_float(0x33000000u+((uint)p.x<<16)+page);
    float y=as_float(0x3f800000u+(page<<7));
    float x=1;
    for(int j=0;j<p.y;j++) { x+=delta; }
    color=(float4)(delta,y,p.y,x);
#elif defined(TEST_acc_alternating)
    float delta=as_float(0x33000000u+((uint)p.x<<16)+page);
    float y=as_float(0x3f800000u+(page<<7));
    float x=1;
    for(int j=0;j<p.y;j++) { x+=((j&1)==0 ? delta : -delta); }
    color=(float4)(delta,y,p.y,x);
#elif defined(TEST_acc_fused)
    float delta=as_float(0x33000000u+((uint)p.x<<16)+page);
    float y=as_float(0x3f800000u+(page<<7));
    float x=1;
    for(int j=0;j<p.y;j++) { x=fma(y,delta,x); }
    color=(float4)(delta,y,p.y,x);
#elif defined(TEST_acc_separate)
    float delta=as_float(0x33000000u+((uint)p.x<<16)+page);
    float y=as_float(0x3f800000u+(page<<7));
    float x=1;
    for(int j=0;j<p.y;j++) { volatile float term=y*delta; x+=term; }
    color=(float4)(delta,y,p.y,x);
#else
#error Unknown accumulator probe
#endif
    write_imagef(dst,p,color);
}
