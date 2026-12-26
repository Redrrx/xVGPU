// Submit a draw through Vulkan and return the raw attachment pixels.
#include "render.h"
#include "util.h"
#include <string.h>

const Api graphics_api = API_VULKAN;

static void require_image(VGPUContext *ctx, VkFormat format, VkImageUsageFlags usage, int msaa) {
    VkImageFormatProperties props;
    if (vkGetPhysicalDeviceImageFormatProperties(ctx->gpu, format, VK_IMAGE_TYPE_2D,
            VK_IMAGE_TILING_OPTIMAL, usage, 0, &props) != VK_SUCCESS ||
        !(props.sampleCounts & pick_samples(msaa)))
        die("unsupported: Vulkan format %d with %d samples", format, msaa ? msaa : 1);
}

static void require_features(VGPUContext *ctx, const Probe *p, const RenderConfig *c, int sample) {
    const VkPhysicalDeviceFeatures *f = &ctx->features;
    if (c->line_width > 1 && !f->wideLines) die("unsupported: wideLines");
    if (c->polygon_line && !f->fillModeNonSolid) die("unsupported: fillModeNonSolid");
    if (c->logic && !f->logicOp) die("unsupported: logicOp");
    if (c->anisotropic && !f->samplerAnisotropy) die("unsupported: samplerAnisotropy");
    if (c->sample_shading && !f->sampleRateShading) die("unsupported: sampleRateShading");
    if (p->needs_half && !ctx->float16) die("unsupported: shaderFloat16");
    if (c->tess_eval && !f->tessellationShader) die("unsupported: hardware tessellation");
    if (c->conservative && (!ctx->conservative || (c->conservative==2 && !ctx->underestimation)))
        die("unsupported: conservative rasterization mode %d",c->conservative);
    if (c->clipped && !f->shaderClipDistance) die("unsupported: shaderClipDistance");
    if (c->image>=IMAGE_BC1 && !f->textureCompressionBC) die("unsupported: BC textures");
    if (c->aniso_limit>ctx->max_anisotropy) die("unsupported: anisotropy %d",c->aniso_limit);
    if (c->fetch) {
        VkFormatProperties props;
        vkGetPhysicalDeviceFormatProperties(ctx->gpu,fetch_format(c->fetch),&props);
        if (!(props.bufferFeatures&VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT)) die("unsupported: %s vertex input",fetch_names[c->fetch]);
    }
    if (c->subgroup && (!(ctx->subgroup.supportedStages&VK_SHADER_STAGE_FRAGMENT_BIT) ||
        (ctx->subgroup.supportedOperations&c->subgroup)!=(uint32_t)c->subgroup)) die("unsupported: fragment subgroup operations");
    if (c->float_mode) {
        const VkPhysicalDeviceFloatControlsProperties *v=&ctx->fp;
        int half=c->fp_bits==16;
        const VkBool32 modes[]={0,
            half?v->shaderDenormPreserveFloat16:v->shaderDenormPreserveFloat32,
            half?v->shaderDenormFlushToZeroFloat16:v->shaderDenormFlushToZeroFloat32,
            half?v->shaderRoundingModeRTEFloat16:v->shaderRoundingModeRTEFloat32,
            half?v->shaderRoundingModeRTZFloat16:v->shaderRoundingModeRTZFloat32,
            half?v->shaderSignedZeroInfNanPreserveFloat16:v->shaderSignedZeroInfNanPreserveFloat32,
        };
        if (!modes[c->float_mode]) die("unsupported: %d-bit float control %d",c->fp_bits,c->float_mode);
    }
    VkFormatProperties target;
    vkGetPhysicalDeviceFormatProperties(ctx->gpu,pick_format(c->format),&target);
    if (c->blend && !(target.optimalTilingFeatures&VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT))
        die("unsupported: blend target %s",targets[c->format].name);
    if (c->tex_u16 || c->tex_srgb) {
        VkFormatProperties props;
        vkGetPhysicalDeviceFormatProperties(ctx->gpu,c->tex_u16?VK_FORMAT_R16_UNORM:VK_FORMAT_R8G8B8A8_SRGB,&props);
        if (!(props.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT)) die("unsupported: texture format");
    }
    if (strstr(c->frag_spv, "/bary") && !ctx->barycentric) die("unsupported: fragmentShaderBarycentric");
    VkImageUsageFlags usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    if (sample >= 0 || p->path == DST_READ) usage |= VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT;
    require_image(ctx, pick_format(c->format), usage, c->msaa);
    if (p->path == STENCIL || c->ds_mode)
        require_image(ctx,depth_format(c),VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT |
                      (c->read ? VK_IMAGE_USAGE_TRANSFER_SRC_BIT : 0), c->msaa);
}

void *capture_graphics(const Probe *p, const RenderConfig *c, Texture tex, int sample, size_t *size) {
    VGPUContext ctx;
    vgpu_init(&ctx);
    if (c->source_pass) {
        VkFormat source=c->source_pass==3 ? VK_FORMAT_R16G16B16A16_SFLOAT :
                        c->source_pass==2 ? VK_FORMAT_R8G8B8A8_SRGB : VK_FORMAT_R8G8B8A8_UNORM;
        require_image(&ctx,source,VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT|VK_IMAGE_USAGE_TRANSFER_SRC_BIT|VK_IMAGE_USAGE_SAMPLED_BIT,0);
    }
    require_features(&ctx, p, c, sample);
    void *pixels;
    if (p->path == TEXTURE)
        pixels = render_test_textured_addr(&ctx, c, tex.data, tex.width, tex.height, p->filter, p->address, size);
    else if (p->path == STENCIL)
        pixels = render_test_stencil_clip(&ctx, c, p->mask_count, c->stencil_ref, size);
    else if (p->path == DST_READ) pixels = render_test_dst_read(&ctx, c, size);
    else if (sample >= 0) pixels = render_test_per_sample(&ctx, c, sample, size);
    else pixels = render_test(&ctx, c, size);
    if (ctx.pass_pixels) {
        *c->pass_output=ctx.pass_pixels;
    }
    vgpu_cleanup(&ctx);
    return pixels;
}
