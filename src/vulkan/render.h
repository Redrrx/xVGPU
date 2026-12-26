// Define the settings shared by Vulkan draw calls.
#ifndef RENDER_H
#define RENDER_H

#include "vk_setup.h"
#include <stdint.h>
#include "tests.h"

static inline VkFormat pick_format(PixelFormat f) {
    static const VkFormat formats[] = {
        [FMT_RGBA8]=VK_FORMAT_R8G8B8A8_UNORM,
        [FMT_FLOAT]=VK_FORMAT_R32G32B32A32_SFLOAT,
        [FMT_BGRA8]=VK_FORMAT_B8G8R8A8_UNORM,
        [FMT_SRGB]=VK_FORMAT_R8G8B8A8_SRGB,
        [FMT_HALF]=VK_FORMAT_R16G16B16A16_SFLOAT,
        [FMT_R8]=VK_FORMAT_R8_UNORM,
        [FMT_RG8]=VK_FORMAT_R8G8_UNORM,
        [FMT_R16]=VK_FORMAT_R16_UNORM,
        [FMT_RG16]=VK_FORMAT_R16G16_UNORM,
        [FMT_RGBA16]=VK_FORMAT_R16G16B16A16_UNORM,
        [FMT_R16F]=VK_FORMAT_R16_SFLOAT,
        [FMT_RG16F]=VK_FORMAT_R16G16_SFLOAT,
        [FMT_R32F]=VK_FORMAT_R32_SFLOAT,
        [FMT_RG32F]=VK_FORMAT_R32G32_SFLOAT,
        [FMT_RGB10A2]=VK_FORMAT_A2B10G10R10_UNORM_PACK32,
        [FMT_R11G11B10]=VK_FORMAT_B10G11R11_UFLOAT_PACK32,
        [FMT_RGB565]=VK_FORMAT_R5G6B5_UNORM_PACK16,
        [FMT_RGBA4]=VK_FORMAT_R4G4B4A4_UNORM_PACK16,
        [FMT_RGB5A1]=VK_FORMAT_R5G5B5A1_UNORM_PACK16,
        [FMT_UINT]=VK_FORMAT_R32G32B32A32_UINT,
    };
    return formats[f];
}
static inline VkFormat depth_format(const RenderConfig *c) {
    if (c->read==READ_D16) return VK_FORMAT_D16_UNORM;
    return c->ds_d32 ? VK_FORMAT_D32_SFLOAT_S8_UINT : VK_FORMAT_D24_UNORM_S8_UINT;
}

static inline VkFormat fetch_format(Fetch f) {
    static const VkFormat formats[]={
        [FETCH_UNORM8]=VK_FORMAT_R8G8B8A8_UNORM,
        [FETCH_SNORM8]=VK_FORMAT_R8G8B8A8_SNORM,
        [FETCH_UINT8]=VK_FORMAT_R8G8B8A8_UINT,
        [FETCH_SINT8]=VK_FORMAT_R8G8B8A8_SINT,
        [FETCH_UNORM16]=VK_FORMAT_R16G16B16A16_UNORM,
        [FETCH_SNORM16]=VK_FORMAT_R16G16B16A16_SNORM,
        [FETCH_UINT16]=VK_FORMAT_R16G16B16A16_UINT,
        [FETCH_SINT16]=VK_FORMAT_R16G16B16A16_SINT,
        [FETCH_FP16]=VK_FORMAT_R16G16B16A16_SFLOAT,
        [FETCH_RGB10A2]=VK_FORMAT_A2B10G10R10_UNORM_PACK32,
        [FETCH_RGB10A2_UINT]=VK_FORMAT_A2B10G10R10_UINT_PACK32,
        [FETCH_RGB10A2_SNORM]=VK_FORMAT_A2B10G10R10_SNORM_PACK32,
        [FETCH_R11G11B10]=VK_FORMAT_B10G11R11_UFLOAT_PACK32,
        [FETCH_UINT32]=VK_FORMAT_R32G32B32A32_UINT,
        [FETCH_SINT32]=VK_FORMAT_R32G32B32A32_SINT,
        [FETCH_FP32]=VK_FORMAT_R32G32B32A32_SFLOAT,
    };
    return formats[f];
}

static inline VkSampleCountFlagBits pick_samples(int msaa) {
    return msaa ? (VkSampleCountFlagBits)msaa : VK_SAMPLE_COUNT_1_BIT;
}

static inline void before_readback(VkCommandBuffer cmd) {
    VkMemoryBarrier bar = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER,
        .srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
        .dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT,
    };
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                         VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 1, &bar, 0, NULL, 0, NULL);
}
VkPipelineColorBlendAttachmentState blend_state(const RenderConfig *cfg);
VkImage create_image(VGPUContext *ctx, int w, int h, VkFormat fmt,
                     VkSampleCountFlagBits samples, VkImageUsageFlags usage, VkDeviceMemory *mem);

void *render_test(VGPUContext *ctx, const RenderConfig *cfg, size_t *out_size);

void *render_test_per_sample(VGPUContext *ctx, const RenderConfig *cfg,
                             int sample_index, size_t *out_size);

void *render_test_textured(VGPUContext *ctx, const RenderConfig *cfg,
                           const uint8_t *tex_data, int tex_w, int tex_h,
                           TexFilter filter, size_t *out_size);

void *render_test_textured_addr(VGPUContext *ctx, const RenderConfig *cfg,
                                const uint8_t *tex_data, int tex_w, int tex_h,
                                TexFilter filter, TexAddr addr,
                                size_t *out_size);

void *render_test_stencil_clip(VGPUContext *ctx, const RenderConfig *cfg,
                               int mask_count, int stencil_ref,
                               size_t *out_size);

void *render_test_dst_read(VGPUContext *ctx, const RenderConfig *cfg, size_t *out_size);

#endif
