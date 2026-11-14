/* Render geometry that samples a 2D RGBA8 texture. Used to probe Lavapipe vs
 * NVIDIA texture-sampling math (filter, address mode, sub-texel precision).
 *
 * Pipeline mirrors render_test() but adds:
 *   - VkSampler (filter selectable)
 *   - VkImage texture (RGBA8 UNORM_PACK8) uploaded via staging
 *   - Descriptor set with COMBINED_IMAGE_SAMPLER bound
 *   - Bound sampler2D in shaders/tex.frag */

#include "render.h"
#include "util.h"
#include <stdlib.h>
#include <string.h>

static VkFormat pick_format_t(PixelFormat f) {
    return f == FMT_FLOAT ? VK_FORMAT_R32G32B32A32_SFLOAT : VK_FORMAT_R8G8B8A8_UNORM;
}
static int pixel_size_t(PixelFormat f) { return f == FMT_FLOAT ? 16 : 4; }

static VkSampleCountFlagBits pick_samples_t(int msaa) {
    if (msaa == 8) return VK_SAMPLE_COUNT_8_BIT;
    if (msaa == 4) return VK_SAMPLE_COUNT_4_BIT;
    if (msaa == 2) return VK_SAMPLE_COUNT_2_BIT;
    return VK_SAMPLE_COUNT_1_BIT;
}

static VkImage create_image_t_mip(VGPUContext *ctx, int w, int h, VkFormat fmt,
                                  VkSampleCountFlagBits samples,
                                  VkImageUsageFlags usage, int mip_levels,
                                  VkDeviceMemory *mem) {
    VkImageCreateInfo info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = fmt,
        .extent = { w, h, 1 },
        .mipLevels = mip_levels, .arrayLayers = 1,
        .samples = samples,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = usage,
    };
    VkImage img;
    if (vkCreateImage(ctx->device, &info, NULL, &img) != VK_SUCCESS)
        die("vkCreateImage failed");

    VkMemoryRequirements req;
    vkGetImageMemoryRequirements(ctx->device, img, &req);
    int mi = vgpu_find_memory(ctx, req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (mi < 0) die("no memory for image");

    VkMemoryAllocateInfo alloc = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = req.size,
        .memoryTypeIndex = mi,
    };
    if (vkAllocateMemory(ctx->device, &alloc, NULL, mem) != VK_SUCCESS)
        die("vkAllocateMemory failed");
    vkBindImageMemory(ctx->device, img, *mem, 0);
    return img;
}

static VkImage create_image_t(VGPUContext *ctx, int w, int h, VkFormat fmt,
                              VkSampleCountFlagBits samples,
                              VkImageUsageFlags usage, VkDeviceMemory *mem) {
    return create_image_t_mip(ctx, w, h, fmt, samples, usage, 1, mem);
}

static VkBuffer create_buffer_t(VGPUContext *ctx, VkDeviceSize size,
                                VkBufferUsageFlags usage,
                                VkMemoryPropertyFlags mem_flags,
                                VkDeviceMemory *mem) {
    VkBufferCreateInfo info = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = size, .usage = usage,
    };
    VkBuffer buf;
    if (vkCreateBuffer(ctx->device, &info, NULL, &buf) != VK_SUCCESS)
        die("vkCreateBuffer failed");
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(ctx->device, buf, &req);
    int mi = vgpu_find_memory(ctx, req.memoryTypeBits, mem_flags);
    if (mi < 0) die("no memory for buffer");
    VkMemoryAllocateInfo alloc = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = req.size,
        .memoryTypeIndex = mi,
    };
    if (vkAllocateMemory(ctx->device, &alloc, NULL, mem) != VK_SUCCESS)
        die("vkAllocateMemory failed");
    vkBindBufferMemory(ctx->device, buf, *mem, 0);
    return buf;
}

static VkShaderModule load_shader_t(VGPUContext *ctx, const char *path) {
    size_t size;
    uint8_t *code = read_file(path, &size);
    if (!code) die("can't read shader: %s", path);
    VkShaderModuleCreateInfo info = {
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = size, .pCode = (uint32_t *)code,
    };
    VkShaderModule mod;
    if (vkCreateShaderModule(ctx->device, &info, NULL, &mod) != VK_SUCCESS)
        die("vkCreateShaderModule failed: %s", path);
    free(code);
    return mod;
}

static VkBuffer upload_vertices_t(VGPUContext *ctx, const Vertex *verts,
                                  int count, VkDeviceMemory *buf_mem,
                                  VkCommandPool pool) {
    VkDeviceSize size = count * sizeof(Vertex);
    VkDeviceMemory staging_mem;
    VkBuffer staging = create_buffer_t(ctx, size,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &staging_mem);
    void *mapped;
    vkMapMemory(ctx->device, staging_mem, 0, size, 0, &mapped);
    memcpy(mapped, verts, size);
    vkUnmapMemory(ctx->device, staging_mem);

    VkBuffer vbuf = create_buffer_t(ctx, size,
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, buf_mem);

    VkCommandBufferAllocateInfo cmd_alloc = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = pool, .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };
    VkCommandBuffer cmd;
    vkAllocateCommandBuffers(ctx->device, &cmd_alloc, &cmd);
    VkCommandBufferBeginInfo begin = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
    };
    vkBeginCommandBuffer(cmd, &begin);
    VkBufferCopy region = { .size = size };
    vkCmdCopyBuffer(cmd, staging, vbuf, 1, &region);
    vkEndCommandBuffer(cmd);
    VkSubmitInfo submit = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .commandBufferCount = 1, .pCommandBuffers = &cmd,
    };
    vkQueueSubmit(ctx->queue, 1, &submit, VK_NULL_HANDLE);
    vkQueueWaitIdle(ctx->queue);
    vkFreeCommandBuffers(ctx->device, pool, 1, &cmd);
    vkDestroyBuffer(ctx->device, staging, NULL);
    vkFreeMemory(ctx->device, staging_mem, NULL);
    return vbuf;
}

/* Upload tex_data into a sampled VkImage. bpt = bytes per texel (4=RGBA8, 1=R8). */
static VkImage upload_texture(VGPUContext *ctx, const uint8_t *tex_data,
                              int tw, int th, VkFormat tex_fmt, int bpt,
                              VkDeviceMemory *tex_mem, VkCommandPool pool) {
    VkImage img = create_image_t(ctx, tw, th, tex_fmt,
        VK_SAMPLE_COUNT_1_BIT,
        VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
        tex_mem);

    VkDeviceSize bytes = (VkDeviceSize)tw * th * bpt;
    VkDeviceMemory staging_mem;
    VkBuffer staging = create_buffer_t(ctx, bytes,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &staging_mem);
    void *mapped;
    vkMapMemory(ctx->device, staging_mem, 0, bytes, 0, &mapped);
    memcpy(mapped, tex_data, bytes);
    vkUnmapMemory(ctx->device, staging_mem);

    VkCommandBufferAllocateInfo cba = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = pool, .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };
    VkCommandBuffer cmd;
    vkAllocateCommandBuffers(ctx->device, &cba, &cmd);
    VkCommandBufferBeginInfo bi = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
    };
    vkBeginCommandBuffer(cmd, &bi);

    /* UNDEFINED → TRANSFER_DST */
    VkImageMemoryBarrier b1 = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
        .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
        .newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = img,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
        .srcAccessMask = 0,
        .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
    };
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                         VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, NULL, 0, NULL, 1, &b1);

    VkBufferImageCopy region = {
        .imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 },
        .imageExtent = { tw, th, 1 },
    };
    vkCmdCopyBufferToImage(cmd, staging, img,
                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

    /* TRANSFER_DST → SHADER_READ_ONLY */
    VkImageMemoryBarrier b2 = b1;
    b2.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    b2.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    b2.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    b2.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
                         VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0, 0, NULL, 0, NULL, 1, &b2);

    vkEndCommandBuffer(cmd);
    VkSubmitInfo submit = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .commandBufferCount = 1, .pCommandBuffers = &cmd,
    };
    vkQueueSubmit(ctx->queue, 1, &submit, VK_NULL_HANDLE);
    vkQueueWaitIdle(ctx->queue);
    vkFreeCommandBuffers(ctx->device, pool, 1, &cmd);
    vkDestroyBuffer(ctx->device, staging, NULL);
    vkFreeMemory(ctx->device, staging_mem, NULL);
    return img;
}

/* Upload an explicit CPU-generated mip chain (box downsample) into a sampled
 * image with `levels` mip levels. Both backends receive identical level data
 * (no GPU mip-gen), so the downsample math need not match NV — the test probes
 * mip storage, view levelCount, sampler maxLod, and NEAREST mip selection. */
static VkImage upload_texture_mips(VGPUContext *ctx, const uint8_t *base,
                                   int bw, int bh, VkFormat fmt, int bpt,
                                   int levels, VkDeviceMemory *tex_mem,
                                   VkCommandPool pool) {
    VkImage img = create_image_t_mip(ctx, bw, bh, fmt, VK_SAMPLE_COUNT_1_BIT,
        VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
        levels, tex_mem);

    int lw[16], lh[16];
    size_t loff[16], total = 0;
    for (int L = 0; L < levels; L++) {
        lw[L] = (bw >> L) < 1 ? 1 : (bw >> L);
        lh[L] = (bh >> L) < 1 ? 1 : (bh >> L);
        loff[L] = total;
        total += (size_t)lw[L] * lh[L] * bpt;
    }
    uint8_t *all = malloc(total);
    memcpy(all, base, (size_t)bw * bh * bpt);
    for (int L = 1; L < levels; L++) {
        uint8_t *dst = all + loff[L];
        uint8_t *src = all + loff[L-1];
        int sw = lw[L-1], sh = lh[L-1];
        for (int y = 0; y < lh[L]; y++) {
            for (int x = 0; x < lw[L]; x++) {
                int sx = x*2, sy = y*2;
                int sx1 = (sx+1 < sw) ? sx+1 : sx;
                int sy1 = (sy+1 < sh) ? sy+1 : sy;
                for (int c = 0; c < bpt; c++) {
                    int s00 = src[(sy *sw + sx )*bpt + c];
                    int s10 = src[(sy *sw + sx1)*bpt + c];
                    int s01 = src[(sy1*sw + sx )*bpt + c];
                    int s11 = src[(sy1*sw + sx1)*bpt + c];
                    dst[(y*lw[L] + x)*bpt + c] = (uint8_t)((s00+s10+s01+s11) / 4);
                }
            }
        }
    }

    VkDeviceMemory staging_mem;
    VkBuffer staging = create_buffer_t(ctx, total,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &staging_mem);
    void *mapped;
    vkMapMemory(ctx->device, staging_mem, 0, total, 0, &mapped);
    memcpy(mapped, all, total);
    vkUnmapMemory(ctx->device, staging_mem);
    free(all);

    VkCommandBufferAllocateInfo cba = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = pool, .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };
    VkCommandBuffer cmd;
    vkAllocateCommandBuffers(ctx->device, &cba, &cmd);
    VkCommandBufferBeginInfo bi = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
    };
    vkBeginCommandBuffer(cmd, &bi);

    VkImageMemoryBarrier b1 = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
        .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
        .newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = img,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, (uint32_t)levels, 0, 1 },
        .srcAccessMask = 0, .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
    };
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                         VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, NULL, 0, NULL, 1, &b1);

    for (int L = 0; L < levels; L++) {
        VkBufferImageCopy region = {
            .bufferOffset = loff[L],
            .imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, (uint32_t)L, 0, 1 },
            .imageExtent = { (uint32_t)lw[L], (uint32_t)lh[L], 1 },
        };
        vkCmdCopyBufferToImage(cmd, staging, img,
                               VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
    }

    VkImageMemoryBarrier b2 = b1;
    b2.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    b2.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    b2.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    b2.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
                         VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0, 0, NULL, 0, NULL, 1, &b2);

    vkEndCommandBuffer(cmd);
    VkSubmitInfo submit = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .commandBufferCount = 1, .pCommandBuffers = &cmd,
    };
    vkQueueSubmit(ctx->queue, 1, &submit, VK_NULL_HANDLE);
    vkQueueWaitIdle(ctx->queue);
    vkFreeCommandBuffers(ctx->device, pool, 1, &cmd);
    vkDestroyBuffer(ctx->device, staging, NULL);
    vkFreeMemory(ctx->device, staging_mem, NULL);
    return img;
}

void *render_test_textured_addr(VGPUContext *ctx, const RenderConfig *cfg,
                                const uint8_t *tex_data, int tex_w, int tex_h,
                                TexFilter filter, TexAddr addr,
                                size_t *out_size);

void *render_test_textured(VGPUContext *ctx, const RenderConfig *cfg,
                           const uint8_t *tex_data, int tex_w, int tex_h,
                           TexFilter filter, size_t *out_size) {
    return render_test_textured_addr(ctx, cfg, tex_data, tex_w, tex_h,
                                     filter, TEX_ADDR_CLAMP_EDGE, out_size);
}

void *render_test_textured_addr(VGPUContext *ctx, const RenderConfig *cfg,
                                const uint8_t *tex_data, int tex_w, int tex_h,
                                TexFilter filter, TexAddr addr,
                                size_t *out_size) {
    VkFormat fmt = pick_format_t(cfg->format);
    VkSampleCountFlagBits samples = pick_samples_t(cfg->msaa);
    int bpp = pixel_size_t(cfg->format);
    int w = cfg->width, h = cfg->height;
    *out_size = w * h * bpp;

    VkDeviceMemory color_mem, resolve_mem, readback_mem;

    VkImage color_img = create_image_t(ctx, w, h, fmt, samples,
        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
        &color_mem);

    VkImage resolve_img = VK_NULL_HANDLE;
    if (cfg->msaa > 0) {
        resolve_img = create_image_t(ctx, w, h, fmt, VK_SAMPLE_COUNT_1_BIT,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
            &resolve_mem);
    }

    VkBuffer staging_buf = create_buffer_t(ctx, *out_size,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &readback_mem);

    VkImageViewCreateInfo iv_info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = fmt,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
    };
    iv_info.image = color_img;
    VkImageView color_view; vkCreateImageView(ctx->device, &iv_info, NULL, &color_view);
    VkImageView resolve_view = VK_NULL_HANDLE;
    if (resolve_img) {
        iv_info.image = resolve_img;
        vkCreateImageView(ctx->device, &iv_info, NULL, &resolve_view);
    }

    /* Render pass — same as render_test */
    VkAttachmentDescription atts[2] = {
        { .format = fmt, .samples = samples,
          .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
          .storeOp = (cfg->msaa > 0) ? VK_ATTACHMENT_STORE_OP_DONT_CARE : VK_ATTACHMENT_STORE_OP_STORE,
          .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
          .finalLayout = (cfg->msaa > 0) ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL },
        { .format = fmt, .samples = VK_SAMPLE_COUNT_1_BIT,
          .loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
          .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
          .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
          .finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL },
    };
    VkAttachmentReference color_ref = { 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    VkAttachmentReference resolve_ref = { 1, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    VkSubpassDescription subpass = {
        .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
        .colorAttachmentCount = 1,
        .pColorAttachments = &color_ref,
        .pResolveAttachments = (cfg->msaa > 0) ? &resolve_ref : NULL,
    };
    VkRenderPassCreateInfo rp_info = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
        .attachmentCount = (cfg->msaa > 0) ? 2u : 1u,
        .pAttachments = atts,
        .subpassCount = 1, .pSubpasses = &subpass,
    };
    VkRenderPass rp; vkCreateRenderPass(ctx->device, &rp_info, NULL, &rp);

    VkImageView fb_views[2] = { color_view, resolve_view };
    VkFramebufferCreateInfo fb_info = {
        .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
        .renderPass = rp,
        .attachmentCount = (cfg->msaa > 0) ? 2u : 1u,
        .pAttachments = fb_views,
        .width = w, .height = h, .layers = 1,
    };
    VkFramebuffer fb; vkCreateFramebuffer(ctx->device, &fb_info, NULL, &fb);

    /* Command pool */
    VkCommandPoolCreateInfo cpi = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .queueFamilyIndex = ctx->queue_family,
    };
    VkCommandPool pool; vkCreateCommandPool(ctx->device, &cpi, NULL, &pool);

    /* Texture upload (RGBA8 by default; R8_UNORM single-channel for glyph masks;
     * explicit mip chain when cfg->mip_levels > 1). */
    int mips = cfg->mip_levels > 1 ? cfg->mip_levels : 1;
    VkFormat tex_fmt = cfg->tex_r8 ? VK_FORMAT_R8_UNORM : VK_FORMAT_R8G8B8A8_UNORM;
    int tex_bpt = cfg->tex_r8 ? 1 : 4;
    VkDeviceMemory tex_mem;
    VkImage tex_img = (mips > 1)
        ? upload_texture_mips(ctx, tex_data, tex_w, tex_h, tex_fmt, tex_bpt, mips, &tex_mem, pool)
        : upload_texture(ctx, tex_data, tex_w, tex_h, tex_fmt, tex_bpt, &tex_mem, pool);
    VkImageView tex_view;
    iv_info.image = tex_img;
    iv_info.format = tex_fmt;
    iv_info.subresourceRange.levelCount = (uint32_t)mips;
    vkCreateImageView(ctx->device, &iv_info, NULL, &tex_view);
    iv_info.subresourceRange.levelCount = 1;

    /* Sampler */
    VkFilter f = (filter == TEX_FILTER_LINEAR) ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    VkSamplerAddressMode am = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    switch (addr) {
        case TEX_ADDR_REPEAT:       am = VK_SAMPLER_ADDRESS_MODE_REPEAT; break;
        case TEX_ADDR_MIRROR:       am = VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT; break;
        case TEX_ADDR_CLAMP_BORDER: am = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER; break;
        default: break;
    }
    VkSamplerCreateInfo si = {
        .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
        .magFilter = f, .minFilter = f,
        .mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST,
        .addressModeU = am,
        .addressModeV = am,
        .addressModeW = am,
        .anisotropyEnable = VK_FALSE,
        .compareEnable = VK_FALSE,
        .borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK,
        .unnormalizedCoordinates = VK_FALSE,
        .maxLod = (cfg->mip_levels > 1) ? (float)cfg->mip_levels : 0.0f,
    };
    VkSampler sampler; vkCreateSampler(ctx->device, &si, NULL, &sampler);

    /* Descriptor: one combined image sampler */
    VkDescriptorSetLayoutBinding dslb = {
        .binding = 0,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .descriptorCount = 1,
        .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
    };
    VkDescriptorSetLayoutCreateInfo dsli = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .bindingCount = 1, .pBindings = &dslb,
    };
    VkDescriptorSetLayout dsl; vkCreateDescriptorSetLayout(ctx->device, &dsli, NULL, &dsl);

    VkDescriptorPoolSize dps = {
        .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, .descriptorCount = 1,
    };
    VkDescriptorPoolCreateInfo dpi = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .maxSets = 1, .poolSizeCount = 1, .pPoolSizes = &dps,
    };
    VkDescriptorPool dpool; vkCreateDescriptorPool(ctx->device, &dpi, NULL, &dpool);

    VkDescriptorSetAllocateInfo dsa = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool = dpool, .descriptorSetCount = 1, .pSetLayouts = &dsl,
    };
    VkDescriptorSet dset; vkAllocateDescriptorSets(ctx->device, &dsa, &dset);

    VkDescriptorImageInfo dii = {
        .sampler = sampler, .imageView = tex_view,
        .imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
    };
    VkWriteDescriptorSet dw = {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = dset, .dstBinding = 0, .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImageInfo = &dii,
    };
    vkUpdateDescriptorSets(ctx->device, 1, &dw, 0, NULL);

    /* Pipeline */
    VkShaderModule vert_mod = load_shader_t(ctx, cfg->vert_spv);
    VkShaderModule frag_mod = load_shader_t(ctx, cfg->frag_spv);
    VkPipelineShaderStageCreateInfo stages[2] = {
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_VERTEX_BIT, .module = vert_mod, .pName = "main" },
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_FRAGMENT_BIT, .module = frag_mod, .pName = "main" },
    };
    VkVertexInputBindingDescription vb_bind = { 0, sizeof(Vertex), VK_VERTEX_INPUT_RATE_VERTEX };
    VkVertexInputAttributeDescription vb_attrs[2] = {
        { 0, 0, VK_FORMAT_R32G32_SFLOAT, 0 },
        { 1, 0, VK_FORMAT_R32G32B32A32_SFLOAT, sizeof(float)*2 },
    };
    VkPipelineVertexInputStateCreateInfo vi = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
        .vertexBindingDescriptionCount = 1, .pVertexBindingDescriptions = &vb_bind,
        .vertexAttributeDescriptionCount = 2, .pVertexAttributeDescriptions = vb_attrs,
    };
    VkPipelineInputAssemblyStateCreateInfo ia = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
        .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
    };
    VkViewport viewport = { 0, 0, w, h, 0, 1 };
    VkRect2D scissor = { {0,0}, {w,h} };
    VkPipelineViewportStateCreateInfo vp = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
        .viewportCount = 1, .pViewports = &viewport,
        .scissorCount = 1, .pScissors = &scissor,
    };
    VkPipelineRasterizationStateCreateInfo rs = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
        .polygonMode = VK_POLYGON_MODE_FILL,
        .cullMode = VK_CULL_MODE_NONE,
        .frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE,
        .lineWidth = 1.0f,
    };
    VkPipelineMultisampleStateCreateInfo ms = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
        .rasterizationSamples = samples,
    };
    VkPipelineColorBlendAttachmentState blend_att = {
        .blendEnable = VK_FALSE, .colorWriteMask = 0xF,
    };
    VkPipelineColorBlendStateCreateInfo cb = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
        .attachmentCount = 1, .pAttachments = &blend_att,
    };

    VkPushConstantRange pc_range = {
        .stageFlags = VK_SHADER_STAGE_VERTEX_BIT, .offset = 0, .size = 8,
    };
    VkPipelineLayoutCreateInfo pli = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .setLayoutCount = 1, .pSetLayouts = &dsl,
        .pushConstantRangeCount = 1, .pPushConstantRanges = &pc_range,
    };
    VkPipelineLayout layout; vkCreatePipelineLayout(ctx->device, &pli, NULL, &layout);

    VkGraphicsPipelineCreateInfo gpi = {
        .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
        .stageCount = 2, .pStages = stages,
        .pVertexInputState = &vi,
        .pInputAssemblyState = &ia,
        .pViewportState = &vp,
        .pRasterizationState = &rs,
        .pMultisampleState = &ms,
        .pColorBlendState = &cb,
        .layout = layout,
        .renderPass = rp,
    };
    VkPipeline pipeline;
    vkCreateGraphicsPipelines(ctx->device, VK_NULL_HANDLE, 1, &gpi, NULL, &pipeline);

    /* Vertex upload */
    VkDeviceMemory vbuf_mem;
    VkBuffer vbuf = upload_vertices_t(ctx, cfg->verts, cfg->vert_count, &vbuf_mem, pool);

    /* Record */
    VkCommandBufferAllocateInfo cba = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = pool, .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };
    VkCommandBuffer cmd; vkAllocateCommandBuffers(ctx->device, &cba, &cmd);
    VkCommandBufferBeginInfo bi = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
    };
    vkBeginCommandBuffer(cmd, &bi);

    float clr_r = cfg->clear.r, clr_g = cfg->clear.g;
    float clr_b = cfg->clear.b, clr_a = cfg->clear.a;
    if (clr_r == 0 && clr_g == 0 && clr_b == 0 && clr_a == 0) clr_a = 1.0f;
    VkClearValue clears[2] = {
        { .color = {{ clr_r, clr_g, clr_b, clr_a }} },
        { .color = {{ clr_r, clr_g, clr_b, clr_a }} },
    };
    VkRenderPassBeginInfo rpb = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
        .renderPass = rp, .framebuffer = fb,
        .renderArea = { {0,0}, {w,h} },
        .clearValueCount = (cfg->msaa > 0) ? 2u : 1u,
        .pClearValues = clears,
    };
    vkCmdBeginRenderPass(cmd, &rpb, VK_SUBPASS_CONTENTS_INLINE);

    float pc_data[2] = { (float)w, (float)h };
    vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_VERTEX_BIT, 0, 8, pc_data);
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &dset, 0, NULL);
    VkDeviceSize voff = 0;
    vkCmdBindVertexBuffers(cmd, 0, 1, &vbuf, &voff);
    vkCmdDraw(cmd, cfg->vert_count, 1, 0, 0);
    vkCmdEndRenderPass(cmd);

    VkImage src_img = (cfg->msaa > 0) ? resolve_img : color_img;
    VkBufferImageCopy copy_region = {
        .imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 },
        .imageExtent = { w, h, 1 },
    };
    vkCmdCopyImageToBuffer(cmd, src_img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           staging_buf, 1, &copy_region);
    vkEndCommandBuffer(cmd);

    VkSubmitInfo submit = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .commandBufferCount = 1, .pCommandBuffers = &cmd,
    };
    vkQueueSubmit(ctx->queue, 1, &submit, VK_NULL_HANDLE);
    vkQueueWaitIdle(ctx->queue);

    void *mapped;
    vkMapMemory(ctx->device, readback_mem, 0, *out_size, 0, &mapped);
    void *pixels = malloc(*out_size);
    memcpy(pixels, mapped, *out_size);
    vkUnmapMemory(ctx->device, readback_mem);

    vkDestroyBuffer(ctx->device, vbuf, NULL);
    vkFreeMemory(ctx->device, vbuf_mem, NULL);
    vkDestroyBuffer(ctx->device, staging_buf, NULL);
    vkFreeMemory(ctx->device, readback_mem, NULL);
    vkDestroyPipeline(ctx->device, pipeline, NULL);
    vkDestroyPipelineLayout(ctx->device, layout, NULL);
    vkDestroyDescriptorPool(ctx->device, dpool, NULL);
    vkDestroyDescriptorSetLayout(ctx->device, dsl, NULL);
    vkDestroySampler(ctx->device, sampler, NULL);
    vkDestroyImageView(ctx->device, tex_view, NULL);
    vkDestroyImage(ctx->device, tex_img, NULL);
    vkFreeMemory(ctx->device, tex_mem, NULL);
    vkDestroyFramebuffer(ctx->device, fb, NULL);
    vkDestroyRenderPass(ctx->device, rp, NULL);
    vkDestroyImageView(ctx->device, color_view, NULL);
    vkDestroyImage(ctx->device, color_img, NULL);
    vkFreeMemory(ctx->device, color_mem, NULL);
    if (resolve_img) {
        vkDestroyImageView(ctx->device, resolve_view, NULL);
        vkDestroyImage(ctx->device, resolve_img, NULL);
        vkFreeMemory(ctx->device, resolve_mem, NULL);
    }
    vkDestroyShaderModule(ctx->device, vert_mod, NULL);
    vkDestroyShaderModule(ctx->device, frag_mod, NULL);
    vkFreeCommandBuffers(ctx->device, pool, 1, &cmd);
    vkDestroyCommandPool(ctx->device, pool, NULL);

    return pixels;
}
