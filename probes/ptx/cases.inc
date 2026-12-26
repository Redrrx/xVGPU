// Read results from individual NVIDIA math instructions.
#define PTX(op, arg, dest) "__asm__ volatile(\"" #op " %0,%1;\":\"=f\"(" #dest "):\"f\"(" #arg "));"
#define HALF_OP(body) "__asm__ volatile(\"{ .reg .f32 x,y,z; .reg .f16 h; " body " }\":\"=h\"(d):\"h\"(a),\"h\"(b));"
#define START "kernel void probe(global "
#define BODY " *out) { uint i=get_global_id(0); "
#define OCTAVE START "float" BODY "float x=as_float(0x3f800000u+i), y, z;"
#define HALVES START "ushort" BODY "ushort a=0x3c00u+(i&255u), b=0x3c00u+(i>>8), d;"
#define EXPAND "cvt.f32.f16 x,%1; cvt.f32.f16 y,%2; "
#define NARROW " cvt.rn.f16.f32 h,z; mov.b16 %0,h;"
#define OCT (1u<<23)
    {"dump_alu", "Seven NVIDIA math instructions.", "f32", "rcp rsqrt sqrt sin cos exp2 log2",
     START "float" BODY "float x=as_float(((i%254+1)<<23) | (i*127u & 0x7fffffu)), y;"
     PTX(rcp.approx.f32,x,y)   "out[i*7]=y;"
     PTX(rsqrt.approx.f32,x,y) "out[i*7+1]=y;"
     PTX(sqrt.approx.f32,x,y)  "out[i*7+2]=y;"
     PTX(sin.approx.f32,x,y)   "out[i*7+3]=y;"
     PTX(cos.approx.f32,x,y)   "out[i*7+4]=y;"
     PTX(ex2.approx.f32,x,y)   "out[i*7+5]=y;"
     PTX(lg2.approx.f32,x,y)   "out[i*7+6]=y; }", 65536, 28},
    {"dump_div16", "NVIDIA division rounded to FP16.", "f16", "division reciprocal_product",
     HALVES HALF_OP(EXPAND "div.rn.f32 z,x,y;" NARROW) "out[2*i]=d;"
     HALF_OP(EXPAND "rcp.approx.f32 y,y; mul.rn.f32 z,x,y;" NARROW) "out[2*i+1]=d; }", 65536, 4},
    {"dump_exp", "NVIDIA exp2 and log2.", "f32", "exp2 log2",
     OCTAVE PTX(ex2.approx.f32,x,y) PTX(lg2.approx.f32,x,z) "out[2*i]=y; out[2*i+1]=z; }", OCT, 8},
    {"dump_fp16fma", "NVIDIA fused FP16 multiply-add.", "f16", "fma",
     HALVES HALF_OP("mov.b16 h,0xbc00; fma.rn.f16 h,%1,%2,h; mov.b16 %0,h;") "out[i]=d; }", 65536, 2},
    {"dump_recip", "NVIDIA reciprocal vs rounded division.", "f32", "reciprocal division",
     OCTAVE PTX(rcp.approx.f32,x,y)
     "__asm__ volatile(\"div.rn.f32 %0,0f3f800000,%1;\":\"=f\"(z):\"f\"(x));"
     "out[2*i]=y; out[2*i+1]=z; }", OCT, 8},
    {"dump_roots", "NVIDIA square root and inverse square root.", "f32", "sqrt rsqrt",
     OCTAVE PTX(sqrt.approx.f32,x,y) PTX(rsqrt.approx.f32,x,z) "out[2*i]=y; out[2*i+1]=z; }", 2*OCT, 8},
    {"dump_sqrt16", "NVIDIA square roots for all FP16 inputs.", "f16", "sqrt_approx sqrt_rn",
     HALVES "a=i;" HALF_OP(EXPAND "sqrt.approx.f32 z,x;" NARROW) "out[2*i]=d;"
     HALF_OP(EXPAND "sqrt.rn.f32 z,x;" NARROW) "out[2*i+1]=d; }", 65536, 4},
