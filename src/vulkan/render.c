// Draw Vulkan geometry and read back the resulting pixels.
#include "render.h"
#include "util.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>

static uint16_t f2h(float f) {
    uint32_t x; memcpy(&x, &f, 4);
    uint32_t sign = (x >> 16) & 0x8000u;
    int32_t exp = (int32_t)((x >> 23) & 0xff) - 127 + 15;
    uint32_t mant = x & 0x7fffffu;
    if (exp <= 0) return (uint16_t)sign;
    if (exp >= 31) return (uint16_t)(sign | 0x7c00u);
    return (uint16_t)(sign | ((uint32_t)exp << 10) | (mant >> 13));
}

static void vgpu_dump_sass(VGPUContext *ctx, VkPipeline pipeline) {
    PFN_vkGetPipelineExecutablePropertiesKHR p_props =
        (PFN_vkGetPipelineExecutablePropertiesKHR)
        vkGetDeviceProcAddr(ctx->device, "vkGetPipelineExecutablePropertiesKHR");
    PFN_vkGetPipelineExecutableInternalRepresentationsKHR p_ir =
        (PFN_vkGetPipelineExecutableInternalRepresentationsKHR)
        vkGetDeviceProcAddr(ctx->device, "vkGetPipelineExecutableInternalRepresentationsKHR");
    PFN_vkGetPipelineExecutableStatisticsKHR p_stat =
        (PFN_vkGetPipelineExecutableStatisticsKHR)
        vkGetDeviceProcAddr(ctx->device, "vkGetPipelineExecutableStatisticsKHR");
    if (!p_props || !p_ir) {
        fprintf(stderr, "[SASS] proc addrs missing (props=%p ir=%p)\n",
                (void *)p_props, (void *)p_ir);
        return;
    }

    const char *path = getenv("VGPU_DUMP_SASS_FILE");
    if (!path) path = "/tmp/nv_sass.txt";
    FILE *out = fopen(path, "w");
    if (!out) { fprintf(stderr, "[SASS] cannot open %s\n", path); return; }

    VkPipelineInfoKHR pinfo = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_INFO_KHR,
        .pipeline = pipeline,
    };

    uint32_t exec_count = 0;
    VkResult r = p_props(ctx->device, &pinfo, &exec_count, NULL);
    if (r != VK_SUCCESS || exec_count == 0) {
        fprintf(stderr, "[SASS] enumerate executables: VkResult=%d count=%u\n", r, exec_count);
        fclose(out);
        return;
    }
    VkPipelineExecutablePropertiesKHR *execs =
        calloc(exec_count, sizeof(*execs));
    for (uint32_t i = 0; i < exec_count; i++)
        execs[i].sType = VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_PROPERTIES_KHR;
    r = p_props(ctx->device, &pinfo, &exec_count, execs);
    if (r != VK_SUCCESS) {
        fprintf(stderr, "[SASS] fill executables: VkResult=%d\n", r);
        free(execs); fclose(out);
        return;
    }

    printf("[SASS] %u pipeline executable(s) -> %s\n", exec_count, path);

    for (uint32_t e = 0; e < exec_count; e++) {
        fprintf(out, "===== EXECUTABLE %u: %s (%s) stages=0x%x subgroupSize=%u =====\n",
                e, execs[e].name, execs[e].description,
                execs[e].stages, execs[e].subgroupSize);
        printf("  exec %u: %s (%s) stages=0x%x\n",
               e, execs[e].name, execs[e].description, execs[e].stages);

        VkPipelineExecutableInfoKHR einfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_INFO_KHR,
            .pipeline = pipeline,
            .executableIndex = e,
        };

        if (p_stat) {
            uint32_t stat_count = 0;
            VkResult sr = p_stat(ctx->device, &einfo, &stat_count, NULL);
            if (sr == VK_SUCCESS && stat_count) {
                VkPipelineExecutableStatisticKHR *stats = calloc(stat_count, sizeof(*stats));
                for (uint32_t i = 0; i < stat_count; i++)
                    stats[i].sType = VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_STATISTIC_KHR;
                p_stat(ctx->device, &einfo, &stat_count, stats);
                fprintf(out, "  --- statistics (%u) ---\n", stat_count);
                for (uint32_t i = 0; i < stat_count; i++) {
                    fprintf(out, "    %-40s = ", stats[i].name);
                    switch (stats[i].format) {
                    case VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_BOOL32_KHR:
                        fprintf(out, "%s", stats[i].value.b32 ? "true" : "false"); break;
                    case VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_INT64_KHR:
                        fprintf(out, "%lld", (long long)stats[i].value.i64); break;
                    case VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_UINT64_KHR:
                        fprintf(out, "%llu", (unsigned long long)stats[i].value.u64); break;
                    case VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_FLOAT64_KHR:
                        fprintf(out, "%f", stats[i].value.f64); break;
                    default: fprintf(out, "?"); break;
                    }
                    fprintf(out, "  (%s)\n", stats[i].description);
                }
                free(stats);
            } else {
                fprintf(out, "  (no statistics: VkResult=%d count=%u)\n", sr, stat_count);
            }
        }

        uint32_t ir_count = 0;
        r = p_ir(ctx->device, &einfo, &ir_count, NULL);
        if (r != VK_SUCCESS || ir_count == 0) {
            fprintf(out, "  (no internal representations: VkResult=%d count=%u)\n", r, ir_count);
            fprintf(stderr, "[SASS] exec %u internal reps: VkResult=%d count=%u\n", e, r, ir_count);
            continue;
        }
        VkPipelineExecutableInternalRepresentationKHR *irs =
            calloc(ir_count, sizeof(*irs));
        for (uint32_t i = 0; i < ir_count; i++)
            irs[i].sType = VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_INTERNAL_REPRESENTATION_KHR;
        r = p_ir(ctx->device, &einfo, &ir_count, irs);
        if (r != VK_SUCCESS) {
            fprintf(out, "  (fill IR metadata failed: VkResult=%d)\n", r);
            free(irs);
            continue;
        }
        for (uint32_t i = 0; i < ir_count; i++)
            if (irs[i].dataSize) irs[i].pData = malloc(irs[i].dataSize);
        r = p_ir(ctx->device, &einfo, &ir_count, irs);
        if (r != VK_SUCCESS)
            fprintf(out, "  (fill IR data failed: VkResult=%d)\n", r);

        for (uint32_t i = 0; i < ir_count; i++) {
            fprintf(out, "----- IR %u/%u: %s (%s) %s, %zu bytes -----\n",
                    i, ir_count, irs[i].name, irs[i].description,
                    irs[i].isText ? "text" : "binary", irs[i].dataSize);
            if (irs[i].pData && irs[i].dataSize) {
                if (irs[i].isText) {
                    fwrite(irs[i].pData, 1, irs[i].dataSize, out);
                    if (((const char *)irs[i].pData)[irs[i].dataSize - 1] != '\n')
                        fputc('\n', out);
                } else {
                    fprintf(out, "(binary blob, %zu bytes, not dumped as text)\n",
                            irs[i].dataSize);
                }
            }
            free(irs[i].pData);
        }
        free(irs);
    }
    free(execs);
    fclose(out);
}

VkImage create_image(VGPUContext *ctx, int w, int h,
                            VkFormat fmt, VkSampleCountFlagBits samples,
                            VkImageUsageFlags usage, VkDeviceMemory *mem) {
    VkImageCreateInfo info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = fmt,
        .extent = { w, h, 1 },
        .mipLevels = 1,
        .arrayLayers = 1,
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

static VkBuffer create_buffer(VGPUContext *ctx, VkDeviceSize size,
                              VkBufferUsageFlags usage,
                              VkMemoryPropertyFlags mem_flags,
                              VkDeviceMemory *mem) {
    VkBufferCreateInfo info = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = size,
        .usage = usage,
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

static VkShaderModule load_shader(VGPUContext *ctx, const char *path) {
    size_t size;
    uint8_t *code = read_file(path, &size);
    if (!code) die("can't read shader: %s", path);

    VkShaderModuleCreateInfo info = {
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = size,
        .pCode = (uint32_t *)code,
    };
    VkShaderModule mod;
    if (vkCreateShaderModule(ctx->device, &info, NULL, &mod) != VK_SUCCESS)
        die("vkCreateShaderModule failed: %s", path);
    free(code);
    return mod;
}

static VkBuffer upload_vertices(VGPUContext *ctx, const Vertex *verts,
                                int count, VkDeviceMemory *buf_mem,
                                VkCommandPool pool) {
    VkDeviceSize size = count * sizeof(Vertex);

    VkDeviceMemory staging_mem;
    VkBuffer staging = create_buffer(ctx, size,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &staging_mem);

    void *mapped;
    vkMapMemory(ctx->device, staging_mem, 0, size, 0, &mapped);
    memcpy(mapped, verts, size);
    vkUnmapMemory(ctx->device, staging_mem);

    VkBuffer vbuf = create_buffer(ctx, size,
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        buf_mem);

    VkCommandBufferAllocateInfo cmd_alloc = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = pool,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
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
        .commandBufferCount = 1,
        .pCommandBuffers = &cmd,
    };
    if (vkQueueSubmit(ctx->queue,1,&submit,VK_NULL_HANDLE)!=VK_SUCCESS ||
        vkQueueWaitIdle(ctx->queue)!=VK_SUCCESS) die("Vulkan submission failed");

    vkFreeCommandBuffers(ctx->device, pool, 1, &cmd);
    vkDestroyBuffer(ctx->device, staging, NULL);
    vkFreeMemory(ctx->device, staging_mem, NULL);
    return vbuf;
}

VkPipelineColorBlendAttachmentState blend_state(const RenderConfig *cfg) {
    VkPipelineColorBlendAttachmentState blend_att = {
        .blendEnable = (cfg->blend != BLEND_OFF) ? VK_TRUE : VK_FALSE,
        .colorWriteMask = cfg->color_write_mask ? cfg->color_write_mask : 0xF,
    };
    VkBlendFactor sc = VK_BLEND_FACTOR_ONE, dc = VK_BLEND_FACTOR_ZERO;
    VkBlendFactor sa = VK_BLEND_FACTOR_ONE, da = VK_BLEND_FACTOR_ZERO;
    switch (cfg->blend) {
        case BLEND_SRC_OVER:
            sc = VK_BLEND_FACTOR_SRC_ALPHA;  dc = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            sa = VK_BLEND_FACTOR_ONE;        da = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA; break;
        case BLEND_PREMUL_OVER:
            sc = VK_BLEND_FACTOR_ONE;        dc = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            sa = VK_BLEND_FACTOR_ONE;        da = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA; break;
        case BLEND_DST_OVER:
            sc = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA; dc = VK_BLEND_FACTOR_ONE;
            sa = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA; da = VK_BLEND_FACTOR_ONE; break;
        case BLEND_SRC_IN:
            sc = VK_BLEND_FACTOR_DST_ALPHA;  dc = VK_BLEND_FACTOR_ZERO;
            sa = VK_BLEND_FACTOR_DST_ALPHA;  da = VK_BLEND_FACTOR_ZERO; break;
        case BLEND_DST_IN:
            sc = VK_BLEND_FACTOR_ZERO;       dc = VK_BLEND_FACTOR_SRC_ALPHA;
            sa = VK_BLEND_FACTOR_ZERO;       da = VK_BLEND_FACTOR_SRC_ALPHA; break;
        case BLEND_SRC_OUT:
            sc = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA; dc = VK_BLEND_FACTOR_ZERO;
            sa = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA; da = VK_BLEND_FACTOR_ZERO; break;
        case BLEND_DST_OUT:
            sc = VK_BLEND_FACTOR_ZERO;       dc = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            sa = VK_BLEND_FACTOR_ZERO;       da = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA; break;
        case BLEND_SRC_ATOP:
            sc = VK_BLEND_FACTOR_DST_ALPHA;  dc = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            sa = VK_BLEND_FACTOR_DST_ALPHA;  da = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA; break;
        case BLEND_DST_ATOP:
            sc = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA; dc = VK_BLEND_FACTOR_SRC_ALPHA;
            sa = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA; da = VK_BLEND_FACTOR_SRC_ALPHA; break;
        case BLEND_XOR:
            sc = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA; dc = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            sa = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA; da = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA; break;
        case BLEND_LIGHTER:
            sc = VK_BLEND_FACTOR_ONE;        dc = VK_BLEND_FACTOR_ONE;
            sa = VK_BLEND_FACTOR_ONE;        da = VK_BLEND_FACTOR_ONE; break;
        case BLEND_COPY:
            sc = VK_BLEND_FACTOR_ONE;        dc = VK_BLEND_FACTOR_ZERO;
            sa = VK_BLEND_FACTOR_ONE;        da = VK_BLEND_FACTOR_ZERO; break;
        case BLEND_MULTIPLY_PREMUL:
            sc = VK_BLEND_FACTOR_DST_COLOR;  dc = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            sa = VK_BLEND_FACTOR_DST_ALPHA;  da = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA; break;
        case BLEND_CONSTANT_TINT:
            sc = VK_BLEND_FACTOR_CONSTANT_COLOR;  dc = VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR;
            sa = VK_BLEND_FACTOR_CONSTANT_ALPHA;  da = VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA; break;
        default: break;
    }
    blend_att.srcColorBlendFactor = sc;
    blend_att.dstColorBlendFactor = dc;
    static const VkBlendOp op[]={VK_BLEND_OP_ADD,VK_BLEND_OP_SUBTRACT,VK_BLEND_OP_REVERSE_SUBTRACT,VK_BLEND_OP_MIN,VK_BLEND_OP_MAX};
    blend_att.colorBlendOp = op[cfg->blend_op];
    blend_att.srcAlphaBlendFactor = sa;
    blend_att.dstAlphaBlendFactor = da;
    blend_att.alphaBlendOp = op[cfg->blend_op];
    return blend_att;
}

static void clear_sweep(VkCommandBuffer cmd) {
    for (int k = 0; k < 4096; k++) {
        float v = k / 4096.0f;
        VkClearAttachment a = {
            .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
            .clearValue.color.float32 = {v, nextafterf(v, -1), nextafterf(v, 1), (k % 255 + 0.5f) / 255}
        };
        VkClearRect r = { .rect = {{(k % 16) * 16, k / 16}, {16, 1}}, .layerCount = 1 };
        vkCmdClearAttachments(cmd, 1, &a, 1, &r);
    }
}

void *render_test(VGPUContext *ctx, const RenderConfig *cfg, size_t *out_size) {
    VkFormat fmt = pick_format(cfg->format);
    VkSampleCountFlagBits samples = pick_samples(cfg->msaa);
    int bpp=cfg->read==READ_D16 ? 2 : cfg->read==READ_STENCIL ? 1 : cfg->read ? 4 : pixel_size(cfg->format);
    int w = cfg->width, h = cfg->height;
    *out_size = w * h * bpp;

    VkDeviceMemory color_mem, resolve_mem, readback_mem, ds_mem = VK_NULL_HANDLE;

    VkImage color_img = create_image(ctx, w, h, fmt, samples,
        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT|VK_IMAGE_USAGE_TRANSFER_SRC_BIT|
        (cfg->source_pass ? VK_IMAGE_USAGE_SAMPLED_BIT : 0),
        &color_mem);

    VkImage resolve_img = VK_NULL_HANDLE;
    if (cfg->msaa > 0) {
        resolve_img = create_image(ctx, w, h, fmt, VK_SAMPLE_COUNT_1_BIT,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
            &resolve_mem);
    }

    VkImage ds_img = VK_NULL_HANDLE;
    VkFormat ds_fmt=depth_format(cfg);
    VkImageAspectFlags ds_aspects=VK_IMAGE_ASPECT_DEPTH_BIT;
    if (cfg->read!=READ_D16) ds_aspects|=VK_IMAGE_ASPECT_STENCIL_BIT;
    if (cfg->ds_mode != DS_OFF) {
        ds_img = create_image(ctx, w, h, ds_fmt, samples,
            VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | (cfg->read ? VK_IMAGE_USAGE_TRANSFER_SRC_BIT : 0),
            &ds_mem);
    }

    VkBuffer staging_buf = create_buffer(ctx, *out_size,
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
    VkImageView color_view;
    vkCreateImageView(ctx->device, &iv_info, NULL, &color_view);

    VkImageView resolve_view = VK_NULL_HANDLE;
    if (resolve_img) {
        iv_info.image = resolve_img;
        vkCreateImageView(ctx->device, &iv_info, NULL, &resolve_view);
    }

    VkImageView ds_view = VK_NULL_HANDLE;
    if (ds_img) {
        VkImageViewCreateInfo dsiv = iv_info;
        dsiv.image = ds_img;
        dsiv.format = ds_fmt;
        dsiv.subresourceRange.aspectMask=ds_aspects;
        vkCreateImageView(ctx->device, &dsiv, NULL, &ds_view);
    }

    VkAttachmentDescription attachments[3] = {
        {
            .format = fmt,
            .samples = samples,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .storeOp = (cfg->msaa > 0 && cfg->load_split == 0)
                ? VK_ATTACHMENT_STORE_OP_DONT_CARE
                : VK_ATTACHMENT_STORE_OP_STORE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = (cfg->msaa > 0)
                ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL
                : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        },
        {
            .format = fmt,
            .samples = VK_SAMPLE_COUNT_1_BIT,
            .loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        },
        {
            .format = ds_fmt,
            .samples = samples,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .storeOp = cfg->read ? VK_ATTACHMENT_STORE_OP_STORE : VK_ATTACHMENT_STORE_OP_DONT_CARE,
            .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .stencilStoreOp = cfg->read==READ_STENCIL ? VK_ATTACHMENT_STORE_OP_STORE : VK_ATTACHMENT_STORE_OP_DONT_CARE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
        },
    };
    int n_atts = 1;
    int resolve_idx = -1, ds_idx = -1;
    if (cfg->msaa > 0) { resolve_idx = n_atts++; }
    if (cfg->ds_mode != DS_OFF) {
        ds_idx = n_atts;
        attachments[n_atts] = attachments[2];
        n_atts++;
    }
    if (cfg->msaa == 0 && cfg->ds_mode != DS_OFF) {
        attachments[1] = attachments[2];
        ds_idx = 1;
    }
    VkAttachmentReference color_ref = { 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    VkAttachmentReference resolve_ref = { resolve_idx >= 0 ? resolve_idx : 0,
                                          VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    VkAttachmentReference ds_ref = { ds_idx >= 0 ? ds_idx : 0,
                                     VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL };
    VkSubpassDescription subpass = {
        .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
        .colorAttachmentCount = 1,
        .pColorAttachments = &color_ref,
        .pResolveAttachments = (cfg->msaa > 0) ? &resolve_ref : NULL,
        .pDepthStencilAttachment = (cfg->ds_mode != DS_OFF) ? &ds_ref : NULL,
    };
    VkRenderPassCreateInfo rp_info = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
        .attachmentCount = n_atts,
        .pAttachments = attachments,
        .subpassCount = 1,
        .pSubpasses = &subpass,
    };
    VkRenderPass rp;
    if (vkCreateRenderPass(ctx->device, &rp_info, NULL, &rp) != VK_SUCCESS)
        die("vkCreateRenderPass failed");

    VkImageView fb_views[3];
    int fb_idx = 0;
    fb_views[fb_idx++] = color_view;
    if (cfg->msaa > 0) fb_views[fb_idx++] = resolve_view;
    if (cfg->ds_mode != DS_OFF) fb_views[fb_idx++] = ds_view;
    VkFramebufferCreateInfo fb_info = {
        .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
        .renderPass = rp,
        .attachmentCount = fb_idx,
        .pAttachments = fb_views,
        .width = w, .height = h, .layers = 1,
    };
    VkFramebuffer fb;
    if (vkCreateFramebuffer(ctx->device, &fb_info, NULL, &fb) != VK_SUCCESS)
        die("vkCreateFramebuffer failed");

    VkShaderModule vert_mod = load_shader(ctx, cfg->vert_spv);
    VkShaderModule frag_mod = load_shader(ctx, cfg->frag_spv);

    VkPipelineShaderStageCreateInfo stages[4] = {
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_VERTEX_BIT, .module = vert_mod, .pName = "main" },
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_FRAGMENT_BIT, .module = frag_mod, .pName = "main" },
    };
    VkPipelineTessellationStateCreateInfo tess={
        .sType=VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_STATE_CREATE_INFO,.patchControlPoints=3,
    };
    if (cfg->tess_eval) {
        stages[2]=stages[0]; stages[3]=stages[0];
        stages[2].stage=VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
        stages[2].module=load_shader(ctx,cfg->tess_control ? cfg->tess_control : "shaders/spacing.tesc.spv");
        stages[3].stage=VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
        stages[3].module=load_shader(ctx,cfg->tess_eval);
    }

    uint32_t vstride = cfg->vtx_fp16 ? 20u : (uint32_t)sizeof(Vertex);
    VkVertexInputBindingDescription vb_bind = { 0, vstride, VK_VERTEX_INPUT_RATE_VERTEX };
    VkVertexInputAttributeDescription vb_attrs[2] = {
        { 0, 0, cfg->vtx_fp16 ? VK_FORMAT_R16G16_SFLOAT : VK_FORMAT_R32G32_SFLOAT, 0 },
        { 1, 0, VK_FORMAT_R32G32B32A32_SFLOAT, cfg->vtx_fp16 ? 4u : (uint32_t)(sizeof(float)*2) },
    };
    VkPipelineVertexInputStateCreateInfo vi = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
        .vertexBindingDescriptionCount = 1, .pVertexBindingDescriptions = &vb_bind,
        .vertexAttributeDescriptionCount = 2, .pVertexAttributeDescriptions = vb_attrs,
    };
    if (cfg->fetch) {
        vb_bind.stride=4*sizeof(uint32_t);
        vb_attrs[0].format=fetch_format(cfg->fetch);
        vi.vertexAttributeDescriptionCount=1;
    }

    VkPrimitiveTopology vk_topo = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    switch (cfg->topology) {
        case PRIM_LINE_LIST:  vk_topo = VK_PRIMITIVE_TOPOLOGY_LINE_LIST;  break;
        case PRIM_LINE_STRIP: vk_topo = VK_PRIMITIVE_TOPOLOGY_LINE_STRIP; break;
        case PRIM_TRIANGLE_STRIP: vk_topo = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP; break;
        case PRIM_TRIANGLE_FAN:   vk_topo = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN;   break;
        case PRIM_POINT_LIST: vk_topo = VK_PRIMITIVE_TOPOLOGY_POINT_LIST; break;
        default:              vk_topo = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    }
    if (cfg->tess_eval) vk_topo=VK_PRIMITIVE_TOPOLOGY_PATCH_LIST;
    VkPipelineInputAssemblyStateCreateInfo ia = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
        .topology = vk_topo,
    };

    VkViewport viewport = { 0, 0, w, h, 0, 1 };
    if (cfg->offset_viewport) viewport=(VkViewport){3,7,249,237,0,1};
    VkRect2D scissor = { {0, 0}, {w, h} };
    if (!cfg->midpass_split && cfg->scissor_w > 0 && cfg->scissor_h > 0) {
        scissor.offset.x = cfg->scissor_x;
        scissor.offset.y = cfg->scissor_y;
        scissor.extent.width = cfg->scissor_w;
        scissor.extent.height = cfg->scissor_h;
    }
    VkPipelineViewportStateCreateInfo vp = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
        .viewportCount = 1, .scissorCount = 1,
    };
    VkDynamicState dyn_states[3] = {
        VK_DYNAMIC_STATE_VIEWPORT,
        VK_DYNAMIC_STATE_SCISSOR,
        VK_DYNAMIC_STATE_BLEND_CONSTANTS,
    };
    VkPipelineDynamicStateCreateInfo dyn = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
        .dynamicStateCount = 3, .pDynamicStates = dyn_states,
    };
    VkPipelineRasterizationConservativeStateCreateInfoEXT conservative={
        .sType=VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_CONSERVATIVE_STATE_CREATE_INFO_EXT,
        .conservativeRasterizationMode=cfg->conservative==2 ? VK_CONSERVATIVE_RASTERIZATION_MODE_UNDERESTIMATE_EXT
                                                           : VK_CONSERVATIVE_RASTERIZATION_MODE_OVERESTIMATE_EXT,
    };

    VkPipelineRasterizationStateCreateInfo rs = {
        .pNext=cfg->conservative ? &conservative : NULL,
        .depthBiasEnable=cfg->depth_constant!=0 || cfg->depth_slope!=0,
        .depthBiasConstantFactor=cfg->depth_constant,
        .depthBiasSlopeFactor=cfg->depth_slope,
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
        .polygonMode = cfg->polygon_line ? VK_POLYGON_MODE_LINE : VK_POLYGON_MODE_FILL,
        .cullMode = VK_CULL_MODE_NONE,
        .frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE,
        .lineWidth = (cfg->line_width > 0.0f) ? cfg->line_width : 1.0f,
    };

    VkPipelineMultisampleStateCreateInfo ms = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
        .rasterizationSamples = samples,
        .alphaToCoverageEnable = cfg->alpha_to_coverage ? VK_TRUE : VK_FALSE,
        .sampleShadingEnable = cfg->sample_shading,
        .minSampleShading = cfg->shading_fraction ? cfg->shading_fraction : 1.0f,
    };

    VkPipelineColorBlendAttachmentState blend_att = blend_state(cfg);
    VkPipelineColorBlendStateCreateInfo cb = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
        .attachmentCount = 1, .pAttachments = &blend_att,
    };
    if (cfg->logic != LOGIC_OFF) {
        cb.logicOpEnable = VK_TRUE;
        switch (cfg->logic) {
            case LOGIC_XOR:    cb.logicOp = VK_LOGIC_OP_XOR; break;
            case LOGIC_AND:    cb.logicOp = VK_LOGIC_OP_AND; break;
            case LOGIC_OR:     cb.logicOp = VK_LOGIC_OP_OR; break;
            case LOGIC_INVERT: cb.logicOp = VK_LOGIC_OP_INVERT; break;
            default: break;
        }
    }

    if (cfg->ds_mode == DS_STENCIL_WRITE) {
        blend_att.colorWriteMask = 0;
    }

    VkPipelineDepthStencilStateCreateInfo dss = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
    };
    if (cfg->ds_mode == DS_DEPTH_TEST || cfg->ds_mode == DS_DEPTH_STENCIL) {
        dss.depthTestEnable = VK_TRUE;
        dss.depthWriteEnable = VK_TRUE;
        dss.depthCompareOp = (cfg->depth_compare_op >= 0)
                             ? (VkCompareOp)cfg->depth_compare_op
                             : VK_COMPARE_OP_LESS;
    }
    if (cfg->ds_mode == DS_STENCIL_WRITE) {
        dss.stencilTestEnable = VK_TRUE;
        dss.front.compareOp = VK_COMPARE_OP_ALWAYS;
        dss.front.passOp = VK_STENCIL_OP_REPLACE;
        dss.front.failOp = VK_STENCIL_OP_KEEP;
        dss.front.depthFailOp = VK_STENCIL_OP_KEEP;
        dss.front.compareMask = 0xff;
        dss.front.writeMask = 0xff;
        dss.front.reference = (uint32_t)cfg->stencil_ref;
        dss.back = dss.front;
    } else if (cfg->ds_mode == DS_STENCIL_TEST || cfg->ds_mode == DS_DEPTH_STENCIL) {
        dss.stencilTestEnable = VK_TRUE;
        dss.front.compareOp = VK_COMPARE_OP_EQUAL;
        dss.front.passOp = VK_STENCIL_OP_KEEP;
        dss.front.failOp = VK_STENCIL_OP_KEEP;
        dss.front.depthFailOp = VK_STENCIL_OP_KEEP;
        dss.front.compareMask = 0xff;
        dss.front.writeMask = 0;
        dss.front.reference = (uint32_t)cfg->stencil_ref;
        if (cfg->read==READ_STENCIL) {
            dss.front.compareOp=VK_COMPARE_OP_ALWAYS;
            dss.front.writeMask=0xff;
            dss.front.reference=128;
            dss.front.passOp=VK_STENCIL_OP_REPLACE;
            dss.front.depthFailOp=VK_STENCIL_OP_INCREMENT_AND_CLAMP;
        }
        dss.back = dss.front;
    }

    VkDescriptorSetLayout ubo_dsl = VK_NULL_HANDLE;
    VkDescriptorPool ubo_pool = VK_NULL_HANDLE;
    VkDescriptorSet ubo_set = VK_NULL_HANDLE;
    VkBuffer ubo_buf = VK_NULL_HANDLE;
    VkDeviceMemory ubo_mem = VK_NULL_HANDLE;
    if (cfg->use_ubo) {
        VkDescriptorSetLayoutBinding b = {
            .binding = 0, .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
            .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        };
        VkDescriptorSetLayoutCreateInfo li = {
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
            .bindingCount = 1, .pBindings = &b,
        };
        vkCreateDescriptorSetLayout(ctx->device, &li, NULL, &ubo_dsl);

        ubo_buf = create_buffer(ctx, 32, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &ubo_mem);
        float u[8] = { (float)w, (float)h, 0, 0, 8193, 1.00048828125f, 0.3333f, 0.00000005f };
        void *um; vkMapMemory(ctx->device, ubo_mem, 0, 32, 0, &um);
        memcpy(um, u, sizeof(u)); vkUnmapMemory(ctx->device, ubo_mem);

        VkDescriptorPoolSize ps = { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1 };
        VkDescriptorPoolCreateInfo pi = {
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
            .maxSets = 1, .poolSizeCount = 1, .pPoolSizes = &ps,
        };
        vkCreateDescriptorPool(ctx->device, &pi, NULL, &ubo_pool);
        VkDescriptorSetAllocateInfo ai = {
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
            .descriptorPool = ubo_pool, .descriptorSetCount = 1, .pSetLayouts = &ubo_dsl,
        };
        vkAllocateDescriptorSets(ctx->device, &ai, &ubo_set);
        VkDescriptorBufferInfo dbi = { ubo_buf, 0, 32 };
        VkWriteDescriptorSet wr = {
            .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
            .dstSet = ubo_set, .dstBinding = 0, .descriptorCount = 1,
            .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, .pBufferInfo = &dbi,
        };
        vkUpdateDescriptorSets(ctx->device, 1, &wr, 0, NULL);
    }

    uint32_t pc_size = cfg->use_xform ? 80 : 32;
    VkPushConstantRange pc_range = {
        .stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        .offset = 0, .size = pc_size,
    };
    VkPipelineLayoutCreateInfo layout_info = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .setLayoutCount = cfg->use_ubo ? 1u : 0u,
        .pSetLayouts = cfg->use_ubo ? &ubo_dsl : NULL,
        .pushConstantRangeCount = cfg->use_ubo ? 0u : 1u,
        .pPushConstantRanges = cfg->use_ubo ? NULL : &pc_range,
    };
    VkPipelineLayout layout;
    vkCreatePipelineLayout(ctx->device, &layout_info, NULL, &layout);

    int dump_sass = ctx->pipeline_exec_props && getenv("VGPU_DUMP_SASS") != NULL;
    VkGraphicsPipelineCreateInfo pipe_info = {
        .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
        .flags = dump_sass ? (VK_PIPELINE_CREATE_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR
                              | VK_PIPELINE_CREATE_CAPTURE_STATISTICS_BIT_KHR) : 0,
        .stageCount = cfg->tess_eval ? 4 : 2, .pStages = stages,
        .pTessellationState = cfg->tess_eval ? &tess : NULL,
        .pVertexInputState = &vi,
        .pInputAssemblyState = &ia,
        .pViewportState = &vp,
        .pRasterizationState = &rs,
        .pMultisampleState = &ms,
        .pColorBlendState = &cb,
        .pDepthStencilState = (cfg->ds_mode != DS_OFF) ? &dss : NULL,
        .pDynamicState = &dyn,
        .layout = layout,
        .renderPass = rp,
    };
    VkPipelineCache pcache = VK_NULL_HANDLE;
    int dump_cache = getenv("VGPU_DUMP_CACHE") != NULL;
    if (dump_cache) {
        VkPipelineCacheCreateInfo ci = { .sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO };
        vkCreatePipelineCache(ctx->device, &ci, NULL, &pcache);
    }
    VkPipeline pipeline;
    if (vkCreateGraphicsPipelines(ctx->device, pcache, 1, &pipe_info, NULL, &pipeline) != VK_SUCCESS)
        die("vkCreateGraphicsPipelines failed");

    if (dump_sass)
        vgpu_dump_sass(ctx, pipeline);

    if (dump_cache && pcache) {
        size_t sz = 0;
        vkGetPipelineCacheData(ctx->device, pcache, &sz, NULL);
        void *buf = malloc(sz);
        vkGetPipelineCacheData(ctx->device, pcache, &sz, buf);
        const char *path = getenv("VGPU_DUMP_CACHE_FILE");
        if (!path) path = "/tmp/nv_pcache.bin";
        FILE *cf = fopen(path, "wb");
        if (cf) { fwrite(buf, 1, sz, cf); fclose(cf); }
        fprintf(stderr, "[CACHE] wrote %zu bytes to %s\n", sz, path);
        free(buf);
        vkDestroyPipelineCache(ctx->device, pcache, NULL);
    }

    VkCommandPoolCreateInfo pool_info = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .queueFamilyIndex = ctx->queue_family,
    };
    VkCommandPool pool;
    vkCreateCommandPool(ctx->device, &pool_info, NULL, &pool);

    VkDeviceMemory vbuf_mem;
    VkBuffer vbuf;
    if (cfg->fetch) {
        VkDeviceSize bytes=(VkDeviceSize)cfg->vert_count*16;
        vbuf=create_buffer(ctx,bytes,VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,&vbuf_mem);
        void *data;
        if (vkMapMemory(ctx->device,vbuf_mem,0,bytes,0,&data)!=VK_SUCCESS) die("map vertex input");
        memcpy(data,cfg->fetch_words,bytes);
        vkUnmapMemory(ctx->device,vbuf_mem);
    } else if (cfg->vtx_fp16) {
        size_t vsz = (size_t)cfg->vert_count * 20;
        uint8_t *packed = malloc(vsz);
        for (int i = 0; i < cfg->vert_count; i++) {
            uint8_t *p = packed + (size_t)i*20;
            uint16_t hx = f2h(cfg->verts[i].x), hy = f2h(cfg->verts[i].y);
            memcpy(p+0, &hx, 2); memcpy(p+2, &hy, 2);
            float col[4] = { cfg->verts[i].r, cfg->verts[i].g, cfg->verts[i].b, cfg->verts[i].a };
            memcpy(p+4, col, 16);
        }
        vbuf = create_buffer(ctx, vsz, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, &vbuf_mem);
        void *vm; vkMapMemory(ctx->device, vbuf_mem, 0, vsz, 0, &vm);
        memcpy(vm, packed, vsz); vkUnmapMemory(ctx->device, vbuf_mem);
        free(packed);
    } else {
        vbuf = upload_vertices(ctx, cfg->verts, cfg->vert_count, &vbuf_mem, pool);
    }
    VkBuffer ibuf = VK_NULL_HANDLE;
    VkDeviceMemory ibuf_mem = VK_NULL_HANDLE;
    VkBuffer indirect_buf = VK_NULL_HANDLE;
    VkDeviceMemory indirect_mem = VK_NULL_HANDLE;

    VkCommandBufferAllocateInfo cmd_alloc = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = pool,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };
    VkCommandBuffer cmd;
    vkAllocateCommandBuffers(ctx->device, &cmd_alloc, &cmd);

    VkCommandBufferBeginInfo begin = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
    };
    vkBeginCommandBuffer(cmd, &begin);

    VkRenderPass rp_load = VK_NULL_HANDLE;
    float clr_r = cfg->clear.r, clr_g = cfg->clear.g;
    float clr_b = cfg->clear.b, clr_a = cfg->clear.a;
    float clr_d = (cfg->clear_depth > 0.0f) ? cfg->clear_depth : 1.0f;
    uint32_t clr_s = (uint32_t)cfg->clear_stencil;
    VkClearValue clears[3] = {
        { .color = {{ clr_r, clr_g, clr_b, clr_a }} },
        { .color = {{ clr_r, clr_g, clr_b, clr_a }} },
        { .depthStencil = { clr_d, clr_s } },
    };
    VkClearValue packed_clears[3] = { clears[0] };
    int packed_n = 1;
    if (cfg->msaa > 0) packed_clears[packed_n++] = clears[1];
    if (cfg->ds_mode != DS_OFF) packed_clears[packed_n++] = clears[2];
    VkRenderPassBeginInfo rp_begin = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
        .renderPass = rp,
        .framebuffer = fb,
        .renderArea = { {0,0}, {w,h} },
        .clearValueCount = packed_n,
        .pClearValues = packed_clears,
    };
    vkCmdBeginRenderPass(cmd, &rp_begin, VK_SUBPASS_CONTENTS_INLINE);

    float pc_data[20] = { w, h, samples, (float)probe_page, 1, 1, 1, 1 };
    if (cfg->use_xform) {
        for (int col = 0; col < 3; col++)
            memcpy(pc_data + 8 + 4 * col, cfg->vs_xform + 3 * col, 2 * sizeof(float));
    }
    if (!cfg->use_ubo) {
        vkCmdPushConstants(cmd, layout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0, pc_size, pc_data);
    }

    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    if (cfg->use_ubo)
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout,
                                0, 1, &ubo_set, 0, NULL);
    VkDeviceSize offset = 0;
    vkCmdBindVertexBuffers(cmd, 0, 1, &vbuf, &offset);

    vkCmdSetViewport(cmd, 0, 1, &viewport);
    vkCmdSetScissor(cmd, 0, 1, &scissor);
    float bc[4] = { cfg->blend_constant[0], cfg->blend_constant[1],
                    cfg->blend_constant[2], cfg->blend_constant[3] };
    if (!cfg->use_blend_constant && bc[0] == 0 && bc[1] == 0 && bc[2] == 0 && bc[3] == 0) {
        bc[0] = bc[1] = bc[2] = bc[3] = 0.5f;
    }
    vkCmdSetBlendConstants(cmd, bc);

    if (cfg->clear_sweep) {
        clear_sweep(cmd);
        vkCmdEndRenderPass(cmd);
    } else if (cfg->indices && cfg->index_count > 0) {
        size_t isz = (size_t)cfg->index_count * sizeof(uint16_t);
        VkBufferCreateInfo bci = {
            .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
            .size = isz,
            .usage = VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
        };
        vkCreateBuffer(ctx->device, &bci, NULL, &ibuf);
        VkMemoryRequirements ireq;
        vkGetBufferMemoryRequirements(ctx->device, ibuf, &ireq);
        int imi = vgpu_find_memory(ctx, ireq.memoryTypeBits,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        if (imi < 0) die("no memory for index buffer");
        VkMemoryAllocateInfo iai = {
            .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
            .allocationSize = ireq.size, .memoryTypeIndex = imi,
        };
        vkAllocateMemory(ctx->device, &iai, NULL, &ibuf_mem);
        vkBindBufferMemory(ctx->device, ibuf, ibuf_mem, 0);
        void *imap;
        vkMapMemory(ctx->device, ibuf_mem, 0, isz, 0, &imap);
        memcpy(imap, cfg->indices, isz);
        vkUnmapMemory(ctx->device, ibuf_mem);
        vkCmdBindIndexBuffer(cmd, ibuf, 0, VK_INDEX_TYPE_UINT16);
        vkCmdDrawIndexed(cmd, cfg->index_count, 1, 0, 0, 0);
        vkCmdEndRenderPass(cmd);
    } else if (cfg->load_split > 0 && cfg->load_split < cfg->vert_count) {
        vkCmdDraw(cmd, cfg->load_split, 1, 0, 0);
        vkCmdEndRenderPass(cmd);

        VkAttachmentDescription load_atts[3];
        memcpy(load_atts, attachments, sizeof(load_atts));
        load_atts[0].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        load_atts[0].initialLayout = (cfg->msaa > 0)
            ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL
            : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        if (ds_idx >= 0) {
            load_atts[ds_idx].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
            load_atts[ds_idx].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
            load_atts[ds_idx].initialLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        }
        VkRenderPassCreateInfo rp_info2 = {
            .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
            .attachmentCount = n_atts,
            .pAttachments = load_atts,
            .subpassCount = 1, .pSubpasses = &subpass,
        };
        VkMemoryBarrier bar = {
            .sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER,
            .srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
            .dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
        };
        vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                             VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, 0, 1, &bar, 0, NULL, 0, NULL);
        if (vkCreateRenderPass(ctx->device, &rp_info2, NULL, &rp_load) != VK_SUCCESS)
            die("vkCreateRenderPass(LOAD) failed");

        VkRenderPassBeginInfo rp_begin2 = {
            .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
            .renderPass = rp_load,
            .framebuffer = fb,
            .renderArea = { {0,0}, {w,h} },
            .clearValueCount = 0, .pClearValues = NULL,
        };
        vkCmdBeginRenderPass(cmd, &rp_begin2, VK_SUBPASS_CONTENTS_INLINE);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        vkCmdBindVertexBuffers(cmd, 0, 1, &vbuf, &offset);
        vkCmdPushConstants(cmd, layout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0, pc_size, pc_data);
        vkCmdDraw(cmd, cfg->vert_count - cfg->load_split, 1, cfg->load_split, 0);
        vkCmdEndRenderPass(cmd);
    } else if (cfg->midpass_split > 0 && cfg->midpass_split < cfg->vert_count) {
        vkCmdDraw(cmd, cfg->midpass_split, 1, 0, 0);
        VkRect2D new_scissor = scissor;
        if (cfg->scissor_w > 0 && cfg->scissor_h > 0) {
            new_scissor.offset.x = cfg->scissor_x;
            new_scissor.offset.y = cfg->scissor_y;
            new_scissor.extent.width = cfg->scissor_w;
            new_scissor.extent.height = cfg->scissor_h;
        } else {
            new_scissor.offset.x = 64; new_scissor.offset.y = 64;
            new_scissor.extent.width = 128; new_scissor.extent.height = 128;
        }
        if (!cfg->midpass_viewport || cfg->scissor_w)
            vkCmdSetScissor(cmd, 0, 1, &new_scissor);
        if (cfg->midpass_viewport) {
            VkViewport new_vp = viewport;
            new_vp.width  = (float)w * 0.5f;
            new_vp.height = (float)h * 0.5f;
            new_vp.x = (float)w * 0.25f;
            new_vp.y = (float)h * 0.25f;
            vkCmdSetViewport(cmd, 0, 1, &new_vp);
        }
        vkCmdDraw(cmd, cfg->vert_count - cfg->midpass_split, 1, cfg->midpass_split, 0);
        vkCmdEndRenderPass(cmd);
    } else if (cfg->use_indirect) {
        uint32_t dic[4] = { (uint32_t)cfg->vert_count, 1, 0, 0 };
        indirect_buf = create_buffer(ctx, sizeof(dic),
            VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &indirect_mem);
        void *imap; vkMapMemory(ctx->device, indirect_mem, 0, sizeof(dic), 0, &imap);
        memcpy(imap, dic, sizeof(dic)); vkUnmapMemory(ctx->device, indirect_mem);
        vkCmdDrawIndirect(cmd, indirect_buf, 0, 1, sizeof(dic));
        vkCmdEndRenderPass(cmd);
    } else {
        uint32_t insts = cfg->instance_count > 1 ? (uint32_t)cfg->instance_count : 1;
        vkCmdDraw(cmd, cfg->vert_count, insts, 0, 0);
        vkCmdEndRenderPass(cmd);
    }

    VkImage src_img = (cfg->msaa > 0) ? resolve_img : color_img;

    VkBufferImageCopy copy_region = {
        .imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 },
        .imageExtent = { w, h, 1 },
    };
    if (cfg->read) {
        VkImageMemoryBarrier b={
            .sType=VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
            .srcAccessMask=VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
            .dstAccessMask=VK_ACCESS_TRANSFER_READ_BIT,
            .srcQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED, .dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,
            .oldLayout=VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
            .newLayout=VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, .image=ds_img,
            .subresourceRange={ds_aspects,0,1,0,1},
        };
        vkCmdPipelineBarrier(cmd,VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT|VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
            VK_PIPELINE_STAGE_TRANSFER_BIT,0,0,NULL,0,NULL,1,&b);
        src_img=ds_img;
        copy_region.imageSubresource.aspectMask=cfg->read==READ_STENCIL ? VK_IMAGE_ASPECT_STENCIL_BIT : VK_IMAGE_ASPECT_DEPTH_BIT;
    } else before_readback(cmd);
    vkCmdCopyImageToBuffer(cmd, src_img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           staging_buf, 1, &copy_region);
    if (cfg->source_pass) {
        VkImageMemoryBarrier b={
            .sType=VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
            .srcAccessMask=VK_ACCESS_TRANSFER_READ_BIT|VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
            .dstAccessMask=VK_ACCESS_SHADER_READ_BIT,
            .srcQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,.dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,
            .oldLayout=VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,.newLayout=VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
            .image=color_img,.subresourceRange={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1},
        };
        vkCmdPipelineBarrier(cmd,VK_PIPELINE_STAGE_TRANSFER_BIT|VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                            VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,0,0,NULL,0,NULL,1,&b);
    }

    vkEndCommandBuffer(cmd);

    VkSubmitInfo submit = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .commandBufferCount = 1, .pCommandBuffers = &cmd,
    };
    if (vkQueueSubmit(ctx->queue,1,&submit,VK_NULL_HANDLE)!=VK_SUCCESS ||
        vkQueueWaitIdle(ctx->queue)!=VK_SUCCESS) die("Vulkan submission failed");

    void *mapped;
    vkMapMemory(ctx->device, readback_mem, 0, *out_size, 0, &mapped);
    void *pixels = malloc(*out_size);
    memcpy(pixels, mapped, *out_size);
    vkUnmapMemory(ctx->device, readback_mem);

    vkDestroyBuffer(ctx->device, vbuf, NULL);
    vkFreeMemory(ctx->device, vbuf_mem, NULL);
    if (ibuf != VK_NULL_HANDLE) {
        vkDestroyBuffer(ctx->device, ibuf, NULL);
        vkFreeMemory(ctx->device, ibuf_mem, NULL);
    }
    if (indirect_buf != VK_NULL_HANDLE) {
        vkDestroyBuffer(ctx->device, indirect_buf, NULL);
        vkFreeMemory(ctx->device, indirect_mem, NULL);
    }
    vkDestroyBuffer(ctx->device, staging_buf, NULL);
    vkFreeMemory(ctx->device, readback_mem, NULL);
    vkDestroyPipeline(ctx->device, pipeline, NULL);
    vkDestroyPipelineLayout(ctx->device, layout, NULL);
    if (cfg->use_ubo) {
        vkDestroyDescriptorPool(ctx->device, ubo_pool, NULL);
        vkDestroyDescriptorSetLayout(ctx->device, ubo_dsl, NULL);
        vkDestroyBuffer(ctx->device, ubo_buf, NULL);
        vkFreeMemory(ctx->device, ubo_mem, NULL);
    }
    vkDestroyFramebuffer(ctx->device, fb, NULL);
    vkDestroyRenderPass(ctx->device, rp_load, NULL);
    vkDestroyRenderPass(ctx->device, rp, NULL);
    vkDestroyImageView(ctx->device, color_view, NULL);
    if (cfg->source_pass) {
        ctx->pass_image=color_img;
        ctx->pass_memory=color_mem;
    } else {
        vkDestroyImage(ctx->device,color_img,NULL);
        vkFreeMemory(ctx->device,color_mem,NULL);
    }
    if (resolve_img) {
        vkDestroyImageView(ctx->device, resolve_view, NULL);
        vkDestroyImage(ctx->device, resolve_img, NULL);
        vkFreeMemory(ctx->device, resolve_mem, NULL);
    }
    if (ds_img) {
        vkDestroyImageView(ctx->device, ds_view, NULL);
        vkDestroyImage(ctx->device, ds_img, NULL);
        vkFreeMemory(ctx->device, ds_mem, NULL);
    }
    if (cfg->tess_eval) {
        vkDestroyShaderModule(ctx->device,stages[2].module,NULL);
        vkDestroyShaderModule(ctx->device,stages[3].module,NULL);
    }
    vkDestroyShaderModule(ctx->device, vert_mod, NULL);
    vkDestroyShaderModule(ctx->device, frag_mod, NULL);
    vkFreeCommandBuffers(ctx->device, pool, 1, &cmd);
    vkDestroyCommandPool(ctx->device, pool, NULL);

    return pixels;
}
