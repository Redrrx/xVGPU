// Run the shared draw with native OpenGL ES shaders, textures and framebuffer state.
#define _GNU_SOURCE
#include "record.h"
#include "tests.h"
#include "util.h"
#include <EGL/egl.h>
#include <GLES3/gl32.h>
#include <EGL/eglext.h>
#include <GLES2/gl2ext.h>
#include <limits.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const Api graphics_api = API_GLES;

static int egl_pci(EGLDeviceEXT device,char pci[13]) {
    PFNEGLQUERYDEVICESTRINGEXTPROC info=(PFNEGLQUERYDEVICESTRINGEXTPROC)eglGetProcAddress("eglQueryDeviceStringEXT");
    if (!info) return 0;
    const char *ext=info(device,EGL_EXTENSIONS);
    if (!ext || strstr(ext,"EGL_MESA_device_software")) return 0;
    const char *node=NULL;
    if (strstr(ext,"EGL_EXT_device_drm_render_node")) node=info(device,EGL_DRM_RENDER_NODE_FILE_EXT);
    if (!node && strstr(ext,"EGL_EXT_device_drm")) node=info(device,EGL_DRM_DEVICE_FILE_EXT);
    struct stat st;
    if (!node || stat(node,&st) || !S_ISCHR(st.st_mode)) return 0;
    char path[128],real[PATH_MAX];
    snprintf(path,sizeof(path),"/sys/dev/char/%u:%u/device",major(st.st_rdev),minor(st.st_rdev));
    if (!realpath(path,real)) return 0;
    const char *base=strrchr(real,'/');
    if (!base || strlen(base+1)!=12) return 0;
    memcpy(pci,base+1,13);
    return 1;
}

static EGLDisplay physical_display(void) {
    const char *wanted=getenv("XVGPU_PCI");
    const char *software=getenv("LIBGL_ALWAYS_SOFTWARE");
    if (software && strcmp(software,"0") && strcasecmp(software,"false"))
        die("software GLES requested, hardware required");
    if (!wanted && !getenv("DRI_PRIME")) return eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (!wanted) die("use --device PCI instead of DRI_PRIME for a verifiable EGL device");
    PFNEGLQUERYDEVICESEXTPROC enumerate=(PFNEGLQUERYDEVICESEXTPROC)eglGetProcAddress("eglQueryDevicesEXT");
    EGLint count;
    if (!enumerate || !enumerate(0,NULL,&count) || count<=0) die("cannot enumerate EGL devices");
    EGLDeviceEXT devices[count];
    if (!enumerate(count,devices,&count)) die("cannot query EGL devices");
    for (int i=0;i<count;i++) {
        char pci[13];
        if (egl_pci(devices[i],pci) && !strcasecmp(pci,wanted))
            return eglGetPlatformDisplay(EGL_PLATFORM_DEVICE_EXT,devices[i],NULL);
    }
    die("no EGL device at %s",wanted);
    return EGL_NO_DISPLAY;
}

static void identify(EGLDisplay display) {
    PFNEGLQUERYDISPLAYATTRIBEXTPROC query=(PFNEGLQUERYDISPLAYATTRIBEXTPROC)eglGetProcAddress("eglQueryDisplayAttribEXT");
    EGLAttrib raw;
    char pci[13];
    if (!query || !query(display,EGL_DEVICE_EXT,&raw) || !egl_pci((EGLDeviceEXT)raw,pci) ||
        !physical_gpu((const char *)glGetString(GL_RENDERER),(const char *)glGetString(GL_VERSION),pci,0,0))
        die("no matching physical GLES GPU with a Linux DRM node");
}
static void check_gl(const char *op) {
    GLenum error = glGetError();
    if (error) die("%s: GLES error %#x", op, error);
}

static void require_extension(const char *name) {
    GLint count;
    glGetIntegerv(GL_NUM_EXTENSIONS, &count);
    for (int i=0; i<count; i++)
        if (!strcmp(name,(const char *)glGetStringi(GL_EXTENSIONS,i))) return;
    die("unsupported: %s",name);
}

static GLuint shader(GLenum type, const char *file, const char *source) {
    char path[256];
    size_t size;
    if (!source) {
        snprintf(path,sizeof(path),"%.*s.es",(int)strlen(file)-4,file);
        source=(const char *)read_file(path,&size);
        if (!source) die("cannot read %s",path);
    } else size=strlen(source);
    GLuint id=glCreateShader(type);
    GLint length=(GLint)size, ok;
    glShaderSource(id,1,&source,&length);
    if (file) free((void *)source);
    glCompileShader(id);
    glGetShaderiv(id,GL_COMPILE_STATUS,&ok);
    if (!ok) {
        char log[4096];
        glGetShaderInfoLog(id,sizeof(log),NULL,log);
        die("%s: %s",file ? path : "inline shader",log);
    }
    return id;
}

static GLuint program(GLuint vs, GLuint fs, const RenderConfig *config) {
    GLuint id=glCreateProgram();
    glAttachShader(id,vs);
    glAttachShader(id,fs);
    if (config && config->tess_eval) {
        GLuint tc=shader(GL_TESS_CONTROL_SHADER,config->tess_control ? config->tess_control : "shaders/spacing.tesc.spv",NULL);
        GLuint te=shader(GL_TESS_EVALUATION_SHADER,config->tess_eval,NULL);
        glAttachShader(id,tc);
        glAttachShader(id,te);
        glDeleteShader(tc);
        glDeleteShader(te);
    }
    glLinkProgram(id);
    glDeleteShader(vs);
    glDeleteShader(fs);
    GLint ok;
    glGetProgramiv(id,GL_LINK_STATUS,&ok);
    if (!ok) {
        char log[4096];
        glGetProgramInfoLog(id,sizeof(log),NULL,log);
        die("GLES link: %s",log);
    }
    glUseProgram(id);
    glDeleteProgram(id);
    return id;
}

static GLuint buffer(GLenum target, const void *data, size_t size) {
    GLuint id;
    glGenBuffers(1,&id);
    glBindBuffer(target,id);
    glBufferData(target,size,data,GL_STATIC_DRAW);
    return id;
}

static void vertices(const RenderConfig *c) {
    GLuint vao;
    glGenVertexArrays(1,&vao);
    glBindVertexArray(vao);
    if (c->vtx_fp16) {
        struct Packed { _Float16 x,y; float color[4]; } packed[c->vert_count];
        for (int i=0; i<c->vert_count; i++) {
            const Vertex *v=c->verts+i;
            packed[i]=(struct Packed){v->x,v->y,{v->r,v->g,v->b,v->a}};
        }
        buffer(GL_ARRAY_BUFFER,packed,sizeof(packed));
        glVertexAttribPointer(0,2,GL_HALF_FLOAT,GL_FALSE,sizeof(*packed),NULL);
        glVertexAttribPointer(1,4,GL_FLOAT,GL_FALSE,sizeof(*packed),(void *)offsetof(struct Packed,color));
    } else {
        buffer(GL_ARRAY_BUFFER,c->verts,sizeof(Vertex)*c->vert_count);
        glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(Vertex),NULL);
        glVertexAttribPointer(1,4,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void *)offsetof(Vertex,r));
    }
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    if (c->indices) buffer(GL_ELEMENT_ARRAY_BUFFER,c->indices,2*c->index_count);
    float pc[20]={c->width,c->height,c->msaa ? c->msaa : 1,(float)probe_page,1,1,1,1};
    if (c->use_xform) for (int j=0; j<3; j++)
        memcpy(pc+8+4*j,c->vs_xform+3*j,2*sizeof(float));
    glBindBufferBase(GL_UNIFORM_BUFFER,2,buffer(GL_UNIFORM_BUFFER,pc,sizeof(pc)));
    if (c->use_ubo) {
        float u[]={c->width,c->height,0,0,8193,1.00048828125f,0.3333f,0.00000005f};
        glBindBufferBase(GL_UNIFORM_BUFFER,0,buffer(GL_UNIFORM_BUFFER,u,sizeof(u)));
    }
}

static void texture(const Probe *p, Texture input) {
    const RenderConfig *c=&p->draw;
    int w=input.width, h=input.height, levels=c->mip_levels ? c->mip_levels : 1;
    if (c->image) {
        int shadow=c->image==IMAGE_D16 || c->image==IMAGE_D32;
        GLenum target=shadow ? GL_TEXTURE_2D : c->image==IMAGE_CUBE ? GL_TEXTURE_CUBE_MAP : GL_TEXTURE_3D;
        GLenum fmt=shadow ? (c->image==IMAGE_D16 ? GL_DEPTH_COMPONENT16 : GL_DEPTH_COMPONENT32F) : GL_RGBA8;
        GLuint id;
        glGenTextures(1,&id);
        glBindTexture(target,id);
        if (target==GL_TEXTURE_3D) {
            glTexStorage3D(target,1,fmt,w,h,8);
            glTexSubImage3D(target,0,0,0,0,w,h,8,GL_RGBA,GL_UNSIGNED_BYTE,input.data);
        } else {
            glTexStorage2D(target,1,fmt,w,h);
            if (shadow) {
                glTexSubImage2D(target,0,0,0,w,h,GL_DEPTH_COMPONENT,c->image==IMAGE_D16 ? GL_UNSIGNED_SHORT : GL_FLOAT,input.data);
                glTexParameteri(target,GL_TEXTURE_COMPARE_MODE,GL_COMPARE_REF_TO_TEXTURE);
                glTexParameteri(target,GL_TEXTURE_COMPARE_FUNC,GL_LEQUAL);
            } else for (int face=0;face<6;face++)
                glTexSubImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X+face,0,0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,
                                (const uint8_t *)input.data+face*w*h*4);
        }
        GLenum f=p->filter==TEX_FILTER_LINEAR ? GL_LINEAR : GL_NEAREST;
        glTexParameteri(target,GL_TEXTURE_MAG_FILTER,f);
        glTexParameteri(target,GL_TEXTURE_MIN_FILTER,f);
        glTexParameteri(target,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
        glTexParameteri(target,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
        glTexParameteri(target,GL_TEXTURE_WRAP_R,GL_CLAMP_TO_EDGE);
        check_gl("texture upload");
        return;
    }
    GLenum fmt=c->tex_half ? GL_R16F : c->tex_u16 ? GL_R16_EXT : c->tex_r8 ? GL_R8 :
               c->tex_float ? GL_R32F : c->tex_srgb ? GL_SRGB8_ALPHA8 : GL_RGBA8;
    GLenum type=c->tex_half ? GL_HALF_FLOAT : c->tex_u16 ? GL_UNSIGNED_SHORT : c->tex_float ? GL_FLOAT : GL_UNSIGNED_BYTE;
    if (c->tex_u16) require_extension("GL_EXT_texture_norm16");
    GLuint id;
    glGenTextures(1,&id);
    glBindTexture(GL_TEXTURE_2D,id);
    glTexStorage2D(GL_TEXTURE_2D,levels,fmt,w,h);
    glPixelStorei(GL_UNPACK_ALIGNMENT,1);
    GLenum channels=(fmt==GL_RGBA8 || fmt==GL_SRGB8_ALPHA8) ? GL_RGBA : GL_RED;
    glTexSubImage2D(GL_TEXTURE_2D,0,0,0,w,h,channels,type,input.data);
    if (c->tagged_levels) {
        uint8_t tag[32*32*4];
        for (int l=1; l<levels; l++) {
            w=w>1?w/2:1; h=h>1?h/2:1;
            memset(tag,32*l,(size_t)w*h*4);
            glTexSubImage2D(GL_TEXTURE_2D,l,0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,tag);
        }
    } else if (levels>1) glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_MIN_LOD,c->lod_min);
    glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_MAX_LOD,c->lod_max ? c->lod_max : levels-1);
    int linear=p->filter==TEX_FILTER_LINEAR;
    GLenum mag=linear ? GL_LINEAR : GL_NEAREST;
    GLenum min=levels==1 ? mag : linear ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_NEAREST;
    static const GLenum wraps[]={GL_CLAMP_TO_EDGE,GL_REPEAT,GL_MIRRORED_REPEAT,GL_CLAMP_TO_BORDER};
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,min);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,mag);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,wraps[p->address]);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,wraps[p->address]);
    if (c->anisotropic) {
        require_extension("GL_EXT_texture_filter_anisotropic");
        float maximum;
        glGetFloatv(0x84FF,&maximum);
        int limit=c->aniso_limit ? c->aniso_limit : 4;
        if (limit>maximum) die("unsupported: %dx anisotropy",limit);
        glTexParameterf(GL_TEXTURE_2D,0x84FE,limit);
    }
    check_gl("texture");
}

static GLuint framebuffer(const RenderConfig *c, int msaa, int depth, GLuint *color) {
    static const GLenum formats[]={GL_RGBA8,GL_RGBA32F,0,GL_SRGB8_ALPHA8,GL_RGBA16F};
    GLenum fmt=formats[c->format];
    if (!fmt) die("unsupported: BGRA8 render target on GLES");
    GLenum target=msaa ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D;
    GLuint fbo;
    glGenFramebuffers(1,&fbo);
    glBindFramebuffer(GL_FRAMEBUFFER,fbo);
    glGenTextures(1,color);
    glBindTexture(target,*color);
    if (msaa) glTexStorage2DMultisample(target,msaa,fmt,c->width,c->height,GL_TRUE);
    else glTexStorage2D(target,1,fmt,c->width,c->height);
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,target,*color,0);
    glBindTexture(target,0);
    if (depth) {
        GLuint ds;
        glGenRenderbuffers(1,&ds);
        glBindRenderbuffer(GL_RENDERBUFFER,ds);
        glRenderbufferStorageMultisample(GL_RENDERBUFFER,msaa,c->ds_d32 ? GL_DEPTH32F_STENCIL8 : GL_DEPTH24_STENCIL8,c->width,c->height);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_STENCIL_ATTACHMENT,GL_RENDERBUFFER,ds);
    }
    check_gl("framebuffer storage");
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE) die("unsupported: GLES framebuffer");
    GLint actual;
    glGetIntegerv(GL_SAMPLES,&actual);
    if (actual!=msaa) die("unsupported: requested %d samples, got %d",msaa,actual);
    return fbo;
}

static void blend(const RenderConfig *c) {
    static const GLenum factors[][2]={
        [BLEND_SRC_OVER]={GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA},
        [BLEND_PREMUL_OVER]={GL_ONE,GL_ONE_MINUS_SRC_ALPHA},
        [BLEND_DST_OVER]={GL_ONE_MINUS_DST_ALPHA,GL_ONE},
        [BLEND_SRC_IN]={GL_DST_ALPHA,GL_ZERO}, [BLEND_DST_IN]={GL_ZERO,GL_SRC_ALPHA},
        [BLEND_SRC_OUT]={GL_ONE_MINUS_DST_ALPHA,GL_ZERO}, [BLEND_DST_OUT]={GL_ZERO,GL_ONE_MINUS_SRC_ALPHA},
        [BLEND_SRC_ATOP]={GL_DST_ALPHA,GL_ONE_MINUS_SRC_ALPHA},
        [BLEND_DST_ATOP]={GL_ONE_MINUS_DST_ALPHA,GL_SRC_ALPHA},
        [BLEND_XOR]={GL_ONE_MINUS_DST_ALPHA,GL_ONE_MINUS_SRC_ALPHA},
        [BLEND_LIGHTER]={GL_ONE,GL_ONE}, [BLEND_COPY]={GL_ONE,GL_ZERO},
        [BLEND_MULTIPLY_PREMUL]={GL_DST_COLOR,GL_ONE_MINUS_SRC_ALPHA},
        [BLEND_CONSTANT_TINT]={GL_CONSTANT_COLOR,GL_ONE_MINUS_CONSTANT_COLOR},
    };
    const float *k=c->blend_constant;
    glBlendColor(k[0],k[1],k[2],k[3]);
    const GLenum *f=factors[c->blend];
    glEnable(GL_BLEND);
    glBlendFuncSeparate(f[0],f[1],c->blend==BLEND_SRC_OVER ? GL_ONE : f[0],f[1]);
    static const GLenum equation[]={GL_FUNC_ADD,GL_FUNC_SUBTRACT,GL_FUNC_REVERSE_SUBTRACT,GL_MIN,GL_MAX};
    glBlendEquation(equation[c->blend_op]);
}

static void stencil(const Probe *p, const RenderConfig *c) {
    static const GLenum ops[]={GL_REPLACE,GL_INCR,GL_DECR,GL_INVERT,GL_INCR_WRAP,GL_DECR_WRAP,GL_ZERO,GL_KEEP};
    static const GLenum cmp[]={GL_EQUAL,GL_NOTEQUAL,GL_LESS,GL_GREATER,GL_LEQUAL,GL_GEQUAL,GL_NEVER,GL_ALWAYS};
    int back=c->stencil_back_pass_op ? c->stencil_back_pass_op-1 : c->stencil_pass_op;
    glEnable(GL_STENCIL_TEST);
    glFrontFace(GL_CW);
    glColorMask(0,0,0,0);
    glStencilMask(c->stencil_write_mask ? c->stencil_write_mask : 255);
    glStencilFunc(GL_ALWAYS,c->stencil_write_ref ? c->stencil_write_ref : c->stencil_ref,255);
    glStencilOpSeparate(GL_FRONT,GL_KEEP,GL_KEEP,ops[c->stencil_pass_op]);
    glStencilOpSeparate(GL_BACK,GL_KEEP,GL_KEEP,ops[back]);
    for (int i=0;i<(c->stencil_mask_repeat ? c->stencil_mask_repeat : 1);i++)
        glDrawArrays(GL_TRIANGLES,0,p->mask_count);
    glColorMask(1,1,1,1);
    glStencilMask(0);
    glStencilFunc(cmp[c->stencil_cmp_op],c->stencil_ref,c->stencil_compare_mask ? c->stencil_compare_mask : 255);
    glDrawArrays(GL_TRIANGLES,p->mask_count,c->vert_count-p->mask_count);
}

static void draw(const Probe *p, const RenderConfig *c, GLuint fbo) {
    static const GLenum modes[]={GL_TRIANGLES,GL_LINES,GL_LINE_STRIP,GL_POINTS,GL_TRIANGLE_STRIP,GL_TRIANGLE_FAN};
    GLenum mode=modes[c->topology];
    if (c->dither) glEnable(GL_DITHER); else glDisable(GL_DITHER);
    if (c->offset_viewport) glViewport(3,7,249,237);
    else glViewport(0,0,c->width,c->height);
    if (p->path==DST_READ) glClearColor(.3f,.5f,.7f,1);
    else glClearColor(c->clear.r,c->clear.g,c->clear.b,c->clear.a);
    glClearDepthf(c->clear_depth);
    glClearStencil(c->clear_stencil);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_STENCIL_BUFFER_BIT);
    if (c->clear_sweep) {
        glEnable(GL_SCISSOR_TEST);
        for (int k=0;k<4096;k++) {
            float v=k/4096.0f;
            glScissor((k%16)*16,k/16,16,1);
            glClearColor(v,nextafterf(v,-1),nextafterf(v,1),(k%255+.5f)/255);
            glClear(GL_COLOR_BUFFER_BIT);
        }
        return;
    }
    if (!strcmp(p->name,"perspective")) require_extension("GL_NV_shader_noperspective_interpolation");
    program(shader(GL_VERTEX_SHADER,c->vert_spv,NULL),shader(GL_FRAGMENT_SHADER,c->frag_spv,NULL),c);
    if (c->tess_eval) { glPatchParameteri(GL_PATCH_VERTICES,3); mode=GL_PATCHES; }
    vertices(c);
    if (p->path==STENCIL) { stencil(p,c); return; }
    if (c->ds_mode) {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_NEVER+c->depth_compare_op);
    }
    if (c->sample_shading) { glEnable(GL_SAMPLE_SHADING); glMinSampleShading(c->shading_fraction ? c->shading_fraction : 1); }
    if (c->alpha_to_coverage) glEnable(GL_SAMPLE_ALPHA_TO_COVERAGE);
    if (c->blend) blend(c);
    if (c->color_write_mask) {
        int m=c->color_write_mask;
        glColorMask(!!(m&1),!!(m&2),!!(m&4),!!(m&8));
    }
    glLineWidth(c->line_width);
    if (c->scissor_w && !c->midpass_split) {
        glEnable(GL_SCISSOR_TEST);
        glScissor(c->scissor_x,c->scissor_y,c->scissor_w,c->scissor_h);
    }
    if (p->path==DST_READ) {
        require_extension("GL_EXT_shader_framebuffer_fetch");
        glDrawArrays(mode,0,3);
        program(shader(GL_VERTEX_SHADER,c->vert_spv,NULL),shader(GL_FRAGMENT_SHADER,NULL,
            "#version 320 es\n#extension GL_EXT_shader_framebuffer_fetch : require\n"
            "precision highp float; layout(location=0) in vec4 frag_color; layout(location=0) inout vec4 dst;"
            "void main(){dst=vec4(frag_color.rgb*dst.rgb,frag_color.a+dst.a*(1.0-frag_color.a));}"),NULL);
        glDrawArrays(mode,3,c->vert_count-3);
    } else if (c->indices) glDrawElements(mode,c->index_count,GL_UNSIGNED_SHORT,NULL);
    else if (c->use_indirect) {
        GLuint command[]={c->vert_count,1,0,0};
        buffer(GL_DRAW_INDIRECT_BUFFER,command,sizeof(command));
        glDrawArraysIndirect(mode,NULL);
    } else if (c->instance_count) glDrawArraysInstanced(mode,0,c->vert_count,c->instance_count);
    else if (c->load_split || c->midpass_split) {
        int split=c->load_split ? c->load_split : c->midpass_split;
        glDrawArrays(mode,0,split);
        if (c->load_split) {
            glBindFramebuffer(GL_FRAMEBUFFER,0);
            glFlush();
            glBindFramebuffer(GL_FRAMEBUFFER,fbo);
        } else {
            if (c->midpass_viewport) glViewport(64,64,128,128);
            if (!c->midpass_viewport || c->scissor_w) {
                glEnable(GL_SCISSOR_TEST);
                glScissor(64,64,128,128);
            }
        }
        glDrawArrays(mode,split,c->vert_count-split);
    } else glDrawArrays(mode,0,c->vert_count);
}

static void resolve(const RenderConfig *c, GLuint fbo, GLuint color, int sample) {
    GLuint output;
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_SAMPLE_ALPHA_TO_COVERAGE);
    glColorMask(1,1,1,1);
    GLuint dest=framebuffer(c,0,0,&output);
    if (sample<0) {
        glBindFramebuffer(GL_READ_FRAMEBUFFER,fbo);
        glBlitFramebuffer(0,0,c->width,c->height,0,0,c->width,c->height,GL_COLOR_BUFFER_BIT,GL_NEAREST);
        glBindFramebuffer(GL_READ_FRAMEBUFFER,dest);
    } else {
        glViewport(0,0,c->width,c->height);
        glBindTexture(GL_TEXTURE_2D_MULTISAMPLE,color);
        GLuint prog=program(shader(GL_VERTEX_SHADER,NULL,
            "#version 320 es\nvoid main(){gl_Position=vec4(gl_VertexID==1?3.0:-1.0,gl_VertexID==2?3.0:-1.0,0,1);}"),
            shader(GL_FRAGMENT_SHADER,NULL,"#version 320 es\nuniform highp sampler2DMS tex; uniform int slot;"
            "layout(location=0) out highp vec4 result; void main(){result=texelFetch(tex,ivec2(gl_FragCoord.xy),slot);}"),NULL);
        glUniform1i(glGetUniformLocation(prog,"slot"),sample);
        glDrawArrays(GL_TRIANGLES,0,3);
    }
    check_gl("MSAA readback");
}

void *capture_graphics(const Probe *p, const RenderConfig *c, Texture input, int sample, size_t *size) {
    EGLDisplay d=physical_display();
    if (!eglInitialize(d,NULL,NULL)) die("eglInitialize failed; use EGL_PLATFORM=surfaceless on headless Mesa");
    const EGLint attrs[]={EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_NONE};
    EGLConfig cfg;
    EGLint count;
    if (!eglChooseConfig(d,attrs,&cfg,1,&count) || !count) die("no ES3 config");
    const EGLint version[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_CONTEXT_MINOR_VERSION,2,EGL_NONE};
    const EGLint dims[]={EGL_WIDTH,1,EGL_HEIGHT,1,EGL_NONE};
    EGLContext ctx=eglCreateContext(d,cfg,EGL_NO_CONTEXT,version);
    EGLSurface surface=eglCreatePbufferSurface(d,cfg,dims);
    if (ctx==EGL_NO_CONTEXT || !eglMakeCurrent(d,surface,surface,ctx)) die("GLES 3.2 required (EGL %#x)",eglGetError());
    identify(d);
    GLuint color;
    GLuint fbo=framebuffer(c,c->msaa,p->path==STENCIL || c->ds_mode,&color);
    if (p->path==TEXTURE) texture(p,input);
    draw(p,c,fbo);
    check_gl("draw");
    if (c->msaa) resolve(c,fbo,color,sample);
    *size=(size_t)c->width*c->height*pixel_size(c->format);
    void *pixels=malloc(*size);
    if (!pixels) die("cannot allocate readback");
    GLenum type=c->format==FMT_FLOAT ? GL_FLOAT : c->format==FMT_HALF ? GL_HALF_FLOAT : GL_UNSIGNED_BYTE;
    glReadPixels(0,0,c->width,c->height,GL_RGBA,type,pixels);
    check_gl("read pixels");
    eglMakeCurrent(d,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
    eglDestroySurface(d,surface);
    eglDestroyContext(d,ctx);
    eglTerminate(d);
    return pixels;
}
