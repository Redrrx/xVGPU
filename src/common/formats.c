// Describe the native bytes copied from GPU attachments and input buffers.
#include "tests.h"

const OutputFormat targets[]={
    [FMT_RGBA8]={"rgba8","u8","R G B A",4},
    [FMT_FLOAT]={"rgba32f","f32","R G B A",16},
    [FMT_BGRA8]={"bgra8","u8","B G R A",4},
    [FMT_SRGB]={"srgb8_alpha8","u8","R G B A",4},
    [FMT_HALF]={"rgba16f","f16","R G B A",8},
    [FMT_R8]={"r8","u8","R",1},
    [FMT_RG8]={"rg8","u8","R G",2},
    [FMT_R16]={"r16","u16","R",2},
    [FMT_RG16]={"rg16","u16","R G",4},
    [FMT_RGBA16]={"rgba16","u16","R G B A",8},
    [FMT_R16F]={"r16f","f16","R",2},
    [FMT_RG16F]={"rg16f","f16","R G",4},
    [FMT_R32F]={"r32f","f32","R",4},
    [FMT_RG32F]={"rg32f","f32","R G",8},
    [FMT_RGB10A2]={"rgb10a2","u32","rgb10a2",4},
    [FMT_R11G11B10]={"r11g11b10","u32","r11g11b10",4},
    [FMT_RGB565]={"rgb565","u16","rgb565",2},
    [FMT_RGBA4]={"rgba4","u16","rgba4",2},
    [FMT_RGB5A1]={"rgb5a1","u16","rgb5a1",2},
    [FMT_UINT]={"rgba32ui","u32","R G B A",16},
};
const char *fetch_names[]={
    [FETCH_UNORM8]="R8G8B8A8_UNORM",
    [FETCH_SNORM8]="R8G8B8A8_SNORM",
    [FETCH_UINT8]="R8G8B8A8_UINT",
    [FETCH_SINT8]="R8G8B8A8_SINT",
    [FETCH_UNORM16]="R16G16B16A16_UNORM",
    [FETCH_SNORM16]="R16G16B16A16_SNORM",
    [FETCH_UINT16]="R16G16B16A16_UINT",
    [FETCH_SINT16]="R16G16B16A16_SINT",
    [FETCH_FP16]="R16G16B16A16_SFLOAT",
    [FETCH_RGB10A2]="A2B10G10R10_UNORM_PACK32",
    [FETCH_RGB10A2_UINT]="A2B10G10R10_UINT_PACK32",
    [FETCH_RGB10A2_SNORM]="A2B10G10R10_SNORM_PACK32",
    [FETCH_R11G11B10]="B10G11R11_UFLOAT_PACK32",
    [FETCH_UINT32]="R32G32B32A32_UINT",
    [FETCH_SINT32]="R32G32B32A32_SINT",
    [FETCH_FP32]="R32G32B32A32_SFLOAT",
};
const char *image_names[]={
    [IMAGE_D16]="D16_UNORM",
    [IMAGE_D32]="D32_SFLOAT",
    [IMAGE_VOLUME]="R8G8B8A8_UNORM",
    [IMAGE_CUBE]="R8G8B8A8_UNORM",
    [IMAGE_RGB10A2]="A2B10G10R10_UNORM_PACK32",
    [IMAGE_R11G11B10]="B10G11R11_UFLOAT_PACK32",
    [IMAGE_RGB9E5]="E5B9G9R9_UFLOAT_PACK32",
    [IMAGE_RGB565]="R5G6B5_UNORM_PACK16",
    [IMAGE_RGBA4]="R4G4B4A4_UNORM_PACK16",
    [IMAGE_RGB5A1]="R5G5B5A1_UNORM_PACK16",
    [IMAGE_BC1]="BC1_RGBA_UNORM_BLOCK",
    [IMAGE_BC2]="BC2_UNORM_BLOCK",
    [IMAGE_BC3]="BC3_UNORM_BLOCK",
    [IMAGE_BC4]="BC4_UNORM_BLOCK",
    [IMAGE_BC5]="BC5_UNORM_BLOCK",
    [IMAGE_BC6H]="BC6H_UFLOAT_BLOCK",
    [IMAGE_BC7]="BC7_UNORM_BLOCK",
    [IMAGE_BC1_SRGB]="BC1_RGBA_SRGB_BLOCK",
    [IMAGE_BC4_SNORM]="BC4_SNORM_BLOCK",
    [IMAGE_BC5_SNORM]="BC5_SNORM_BLOCK",
    [IMAGE_BC6H_SFLOAT]="BC6H_SFLOAT_BLOCK",
    [IMAGE_BC7_SRGB]="BC7_SRGB_BLOCK",
};
int block_bytes(ImageSource image) {
    static const int bytes[]={
        [IMAGE_D16]=2,
        [IMAGE_D32]=4,
        [IMAGE_VOLUME]=4,
        [IMAGE_CUBE]=4,
        [IMAGE_RGB10A2]=4,
        [IMAGE_R11G11B10]=4,
        [IMAGE_RGB9E5]=4,
        [IMAGE_RGB565]=2,
        [IMAGE_RGBA4]=2,
        [IMAGE_RGB5A1]=2,
        [IMAGE_BC1]=8,
        [IMAGE_BC2]=16,
        [IMAGE_BC3]=16,
        [IMAGE_BC4]=8,
        [IMAGE_BC5]=16,
        [IMAGE_BC6H]=16,
        [IMAGE_BC7]=16,
        [IMAGE_BC1_SRGB]=8,
        [IMAGE_BC4_SNORM]=8,
        [IMAGE_BC5_SNORM]=16,
        [IMAGE_BC6H_SFLOAT]=16,
        [IMAGE_BC7_SRGB]=16,
    };
    return bytes[image];
}
size_t texture_bytes(const RenderConfig *c, int w, int h) {
    size_t pixels=(size_t)w*h;
    if (c->image>=IMAGE_BC1) return ((w+3)/4)*((h+3)/4)*block_bytes(c->image);
    if (c->image==IMAGE_VOLUME) return pixels*8*4;
    if (c->image==IMAGE_CUBE) return pixels*6*4;
    if (c->image) return pixels*block_bytes(c->image);
    return pixels*(c->tex_r8 ? 1 : c->tex_half || c->tex_u16 ? 2 : 4);
}
