#include "render.h"
#include "util.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>

/* float -> IEEE half (round toward zero). Exact for fp16-representable inputs,
 * which is all this probe's fp16 test geometry uses. */
static uint16_t f2h(float f) {
    uint32_t x; memcpy(&x, &f, 4);
    uint32_t sign = (x >> 16) & 0x8000u;
    int32_t exp = (int32_t)((x >> 23) & 0xff) - 127 + 15;
    uint32_t mant = x & 0x7fffffu;
    if (exp <= 0) return (uint16_t)sign;
    if (exp >= 31) return (uint16_t)(sign | 0x7c00u);
    return (uint16_t)(sign | ((uint32_t)exp << 10) | (mant >> 13));
}

/* Dump compiled shader executables (e.g. NVIDIA SASS) of a created pipeline
 * using VK_KHR_pipeline_executable_properties. Gated by VGPU_DUMP_SASS at the
 * call site. Writes to $VGPU_DUMP_SASS_FILE or /tmp/nv_sass.txt, and echoes a
 * short summary to stdout. Best-effort: on any failure it prints the VkResult
 * and returns without aborting the render. */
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

        /* Statistics (register/instruction counts etc). NV exposes these even
         * when it returns no internal representations. */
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
        /* First call fills the metadata incl. dataSize for each IR. */
        r = p_ir(ctx->device, &einfo, &ir_count, irs);
        if (r != VK_SUCCESS) {
            fprintf(out, "  (fill IR metadata failed: VkResult=%d)\n", r);
            free(irs);
            continue;
        }
        /* Allocate buffers for the text/binary data of each IR, then refill. */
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
                    /* pData is a NUL-terminated (or sized) char* disassembly. */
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

/* Convert our format enum to VkFormat */
static VkFormat pick_format(PixelFormat f) {
    switch (f) {
    case FMT_FLOAT: return VK_FORMAT_R32G32B32A32_SFLOAT;
    case FMT_BGRA8: return VK_FORMAT_B8G8R8A8_UNORM;
    case FMT_SRGB:  return VK_FORMAT_R8G8B8A8_SRGB;
    case FMT_RGBA8:
    default:        return VK_FORMAT_R8G8B8A8_UNORM;
    }
}

/* Bytes per pixel */
static int pixel_size(PixelFormat f) {
    return f == FMT_FLOAT ? 16 : 4;
}

/* Convert msaa count to VkSampleCountFlagBits */
static VkSampleCountFlagBits pick_samples(int msaa) {
    if (msaa == 8) return VK_SAMPLE_COUNT_8_BIT;
    if (msaa == 4) return VK_SAMPLE_COUNT_4_BIT;
    if (msaa == 2) return VK_SAMPLE_COUNT_2_BIT;
    return VK_SAMPLE_COUNT_1_BIT;
}

/* Create a VkImage + allocate memory for it */
static VkImage create_image(VGPUContext *ctx, int w, int h,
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

/* Create a VkBuffer + allocate host-visible memory */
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

/* Load a .spv file and create a shader module */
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

/* Upload vertex data to a device-local buffer via staging */
static VkBuffer upload_vertices(VGPUContext *ctx, const Vertex *verts,
                                int count, VkDeviceMemory *buf_mem,
                                VkCommandPool pool) {
    VkDeviceSize size = count * sizeof(Vertex);

    /* Staging buffer (host-visible) */
    VkDeviceMemory staging_mem;
    VkBuffer staging = create_buffer(ctx, size,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &staging_mem);

    /* Copy vertex data into staging */
    void *mapped;
    vkMapMemory(ctx->device, staging_mem, 0, size, 0, &mapped);
    memcpy(mapped, verts, size);
    vkUnmapMemory(ctx->device, staging_mem);

    /* Device-local vertex buffer */
    VkBuffer vbuf = create_buffer(ctx, size,
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        buf_mem);

    /* Copy staging -> device via command buffer */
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
    vkQueueSubmit(ctx->queue, 1, &submit, VK_NULL_HANDLE);
    vkQueueWaitIdle(ctx->queue);

    vkFreeCommandBuffers(ctx->device, pool, 1, &cmd);
    vkDestroyBuffer(ctx->device, staging, NULL);
    vkFreeMemory(ctx->device, staging_mem, NULL);
    return vbuf;
}

void *render_test(VGPUContext *ctx, const RenderConfig *cfg, size_t *out_size) {
    VkFormat fmt = pick_format(cfg->format);
    VkSampleCountFlagBits samples = pick_samples(cfg->msaa);
    int bpp = pixel_size(cfg->format);
    int w = cfg->width, h = cfg->height;
    *out_size = w * h * bpp;

    /* --- Create images --- */
    VkDeviceMemory color_mem, resolve_mem, readback_mem, ds_mem = VK_NULL_HANDLE;

    /* Color target (possibly multisampled) */
    VkImage color_img = create_image(ctx, w, h, fmt, samples,
        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
        &color_mem);

    /* If MSAA: we also need a single-sample resolve target */
    VkImage resolve_img = VK_NULL_HANDLE;
    if (cfg->msaa > 0) {
        resolve_img = create_image(ctx, w, h, fmt, VK_SAMPLE_COUNT_1_BIT,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
            &resolve_mem);
    }

    /* Optional depth/stencil attachment. D24_UNORM_S8_UINT — common combined
     * depth+stencil format supported by both NV and Lavapipe. */
    VkImage ds_img = VK_NULL_HANDLE;
    VkFormat ds_fmt = cfg->ds_d32 ? VK_FORMAT_D32_SFLOAT_S8_UINT
                                  : VK_FORMAT_D24_UNORM_S8_UINT;
    if (cfg->ds_mode != DS_OFF) {
        ds_img = create_image(ctx, w, h, ds_fmt, samples,
            VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
            &ds_mem);
    }

    /* Staging buffer for readback */
    VkBuffer staging_buf = create_buffer(ctx, *out_size,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &readback_mem);

    /* --- Image views --- */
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
        dsiv.subresourceRange.aspectMask =
            VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
        vkCreateImageView(ctx->device, &dsiv, NULL, &ds_view);
    }

    /* --- Render pass --- */
    VkAttachmentDescription attachments[3] = {
        { /* color */
            .format = fmt,
            .samples = samples,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            /* Normally DONT_CARE at MSAA (only resolve is kept). For
             * load_split (2-pass) tests we must preserve the multisampled
             * image between passes — set STORE in that case. */
            .storeOp = (cfg->msaa > 0 && cfg->load_split == 0)
                ? VK_ATTACHMENT_STORE_OP_DONT_CARE
                : VK_ATTACHMENT_STORE_OP_STORE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = (cfg->msaa > 0)
                ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL
                : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        },
        { /* resolve */
            .format = fmt,
            .samples = VK_SAMPLE_COUNT_1_BIT,
            .loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        },
        { /* depth/stencil (optional, slot 2) */
            .format = ds_fmt,
            .samples = samples,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
            .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
        },
    };
    /* Pack attachment indices: color always 0, then optional resolve, then optional ds */
    int n_atts = 1;
    int resolve_idx = -1, ds_idx = -1;
    if (cfg->msaa > 0) { resolve_idx = n_atts++; }
    if (cfg->ds_mode != DS_OFF) {
        ds_idx = n_atts;
        attachments[n_atts] = attachments[2];
        n_atts++;
    }
    /* Move resolve attachment if it ended up at slot 1 (it was already at slot 1 above). */
    /* attachments[] is laid out: 0=color, 1=resolve(if msaa), 2=ds(if used).
     * If no msaa but ds is used, ds must shift to slot 1. */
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

    /* --- Framebuffer --- */
    /* Framebuffer attachments must be in the same order as render-pass attachments.
     * Layout: [color] [resolve_if_msaa] [ds_if_used]. */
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

    /* --- Pipeline --- */
    VkShaderModule vert_mod = load_shader(ctx, cfg->vert_spv);
    VkShaderModule frag_mod = load_shader(ctx, cfg->frag_spv);

    VkPipelineShaderStageCreateInfo stages[2] = {
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_VERTEX_BIT, .module = vert_mod, .pName = "main" },
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_FRAGMENT_BIT, .module = frag_mod, .pName = "main" },
    };

    /* Vertex input: pos(vec2) + color(vec4). Default fp32 pos (24B stride);
     * fp16 pos packs to 20B (2×half + 4×float). */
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

    VkPrimitiveTopology vk_topo = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    switch (cfg->topology) {
        case PRIM_LINE_LIST:  vk_topo = VK_PRIMITIVE_TOPOLOGY_LINE_LIST;  break;
        case PRIM_LINE_STRIP: vk_topo = VK_PRIMITIVE_TOPOLOGY_LINE_STRIP; break;
        case PRIM_TRIANGLE_STRIP: vk_topo = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP; break;
        case PRIM_TRIANGLE_FAN:   vk_topo = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN;   break;
        case PRIM_POINT_LIST: vk_topo = VK_PRIMITIVE_TOPOLOGY_POINT_LIST; break;
        default:              vk_topo = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    }
    VkPipelineInputAssemblyStateCreateInfo ia = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
        .topology = vk_topo,
    };

    VkViewport viewport = { 0, 0, w, h, 0, 1 };
    VkRect2D scissor = { {0, 0}, {w, h} };
    if (cfg->scissor_w > 0 && cfg->scissor_h > 0) {
        scissor.offset.x = cfg->scissor_x;
        scissor.offset.y = cfg->scissor_y;
        scissor.extent.width = cfg->scissor_w;
        scissor.extent.height = cfg->scissor_h;
    }
    /* Skia uses dynamic viewport + scissor — bake that pattern in. Static
     * values supplied via vkCmdSetViewport/vkCmdSetScissor at draw time. */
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

    VkPipelineRasterizationStateCreateInfo rs = {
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
    };

    VkPipelineColorBlendAttachmentState blend_att = {
        .blendEnable = (cfg->blend != BLEND_OFF) ? VK_TRUE : VK_FALSE,
        .colorWriteMask = cfg->color_write_mask ? cfg->color_write_mask : 0xF,
    };
    /* All modes use BLEND_OP_ADD. srcAlpha/dstAlpha follow Canvas2D semantics:
     * for over-style modes the alpha pair mirrors the color pair on the
     * premultiplied surface (Skia renders premultiplied internally). */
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
            /* Canvas2D "multiply" on premultiplied: src * dst + dst * (1-src.a). */
            sc = VK_BLEND_FACTOR_DST_COLOR;  dc = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            sa = VK_BLEND_FACTOR_DST_ALPHA;  da = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA; break;
        case BLEND_CONSTANT_TINT:
            /* src·k + dst·(1-k) where k = blend constant. Tests dynamic
             * vkCmdSetBlendConstants — Skia sets via VK_DYNAMIC_STATE_BLEND_CONSTANTS. */
            sc = VK_BLEND_FACTOR_CONSTANT_COLOR;  dc = VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR;
            sa = VK_BLEND_FACTOR_CONSTANT_ALPHA;  da = VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA; break;
        default: break;
    }
    blend_att.srcColorBlendFactor = sc;
    blend_att.dstColorBlendFactor = dc;
    blend_att.colorBlendOp        = VK_BLEND_OP_ADD;
    blend_att.srcAlphaBlendFactor = sa;
    blend_att.dstAlphaBlendFactor = da;
    blend_att.alphaBlendOp        = VK_BLEND_OP_ADD;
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

    /* If STENCIL_WRITE: disable color writes (we only update stencil). */
    if (cfg->ds_mode == DS_STENCIL_WRITE) {
        blend_att.colorWriteMask = 0;
    }

    /* Depth/stencil pipeline state. */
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
        dss.back = dss.front;
    }

    /* UBO path (Skia paint uniform layout): set=0,binding=0 {vec2 size; vec4 fill}.
     * std140: size@0, fill@16 → 32 bytes. Output must match the push-constant path. */
    VkDescriptorSetLayout ubo_dsl = VK_NULL_HANDLE;
    VkDescriptorPool ubo_pool = VK_NULL_HANDLE;
    VkDescriptorSet ubo_set = VK_NULL_HANDLE;
    VkBuffer ubo_buf = VK_NULL_HANDLE;
    VkDeviceMemory ubo_mem = VK_NULL_HANDLE;
    if (cfg->use_ubo) {
        VkDescriptorSetLayoutBinding b = {
            .binding = 0, .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
            .descriptorCount = 1, .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
        };
        VkDescriptorSetLayoutCreateInfo li = {
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
            .bindingCount = 1, .pBindings = &b,
        };
        vkCreateDescriptorSetLayout(ctx->device, &li, NULL, &ubo_dsl);

        ubo_buf = create_buffer(ctx, 32, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &ubo_mem);
        float u[8] = { (float)w, (float)h, 0, 0, 1, 1, 1, 1 };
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

    /* Push constants: vec2 size + vec4 color (= 24 bytes) plus optional
     * 3-column 2D affine matrix (3 × vec4 = 48 bytes) for xform tests. */
    uint32_t pc_size = cfg->use_xform ? 72 : 24;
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

    /* If the pipeline-executable-properties extension is enabled and the user
     * asked to dump SASS, set the capture flags so the driver retains the
     * compiled internal representation(s) for read-back below. */
    int dump_sass = ctx->pipeline_exec_props && getenv("VGPU_DUMP_SASS") != NULL;
    VkGraphicsPipelineCreateInfo pipe_info = {
        .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
        .flags = dump_sass ? (VK_PIPELINE_CREATE_CAPTURE_INTERNAL_REPRESENTATIONS_BIT_KHR
                              | VK_PIPELINE_CREATE_CAPTURE_STATISTICS_BIT_KHR) : 0,
        .stageCount = 2, .pStages = stages,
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
    /* VGPU: capture NV's compiled pipeline binary (FS microcode with embedded
     * fp32 constants) via vkGetPipelineCacheData. Gated VGPU_DUMP_CACHE. */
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

    /* --- Command pool + buffer --- */
    VkCommandPoolCreateInfo pool_info = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .queueFamilyIndex = ctx->queue_family,
    };
    VkCommandPool pool;
    vkCreateCommandPool(ctx->device, &pool_info, NULL, &pool);

    /* Upload vertices (fp32 via staging, or fp16-packed host-visible). */
    VkDeviceMemory vbuf_mem;
    VkBuffer vbuf;
    if (cfg->vtx_fp16) {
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

    /* Record draw commands */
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

    /* Begin render pass — use cfg->clear if non-zero, else black opaque */
    float clr_r = cfg->clear.r, clr_g = cfg->clear.g;
    float clr_b = cfg->clear.b, clr_a = cfg->clear.a;
    if (clr_r == 0 && clr_g == 0 && clr_b == 0 && clr_a == 0) clr_a = 1.0f;
    float clr_d = (cfg->clear_depth > 0.0f) ? cfg->clear_depth : 1.0f;
    uint32_t clr_s = (uint32_t)cfg->clear_stencil;
    VkClearValue clears[3] = {
        { .color = {{ clr_r, clr_g, clr_b, clr_a }} },
        { .color = {{ clr_r, clr_g, clr_b, clr_a }} },
        { .depthStencil = { clr_d, clr_s } },
    };
    /* Pack clear values to match attachment order. */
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

    /* Push constants: image size + fill color (24B) plus optional 3-column
     * xform matrix (48B) appended for xform tests. Layout matches GLSL std140
     * (each "column" padded to vec4 = 16B). */
    float pc_data[18];
    pc_data[0] = (float)w; pc_data[1] = (float)h;
    pc_data[2] = 1; pc_data[3] = 1; pc_data[4] = 1; pc_data[5] = 1;
    if (cfg->use_xform) {
        /* cfg->vs_xform[9] in column-major: (m00, m10, m20, m01, m11, m21, m02, m12, m22).
         * We only use the 2x3 part (drop the third row). Pack into 3 vec4s.
         * vec4 layout in GLSL std140 PC: aligned at 16B. */
        pc_data[6]  = cfg->vs_xform[0]; pc_data[7]  = cfg->vs_xform[1]; pc_data[8]  = 0; pc_data[9]  = 0;
        pc_data[10] = cfg->vs_xform[3]; pc_data[11] = cfg->vs_xform[4]; pc_data[12] = 0; pc_data[13] = 0;
        pc_data[14] = cfg->vs_xform[6]; pc_data[15] = cfg->vs_xform[7]; pc_data[16] = 0; pc_data[17] = 0;
    }
    if (!cfg->use_ubo) {
        vkCmdPushConstants(cmd, layout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0, cfg->use_xform ? 72 : 24, pc_data);
    }

    /* Draw — indexed if cfg->indices provided, else non-indexed. */
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    if (cfg->use_ubo)
        vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout,
                                0, 1, &ubo_set, 0, NULL);
    VkDeviceSize offset = 0;
    vkCmdBindVertexBuffers(cmd, 0, 1, &vbuf, &offset);

    /* Dynamic viewport + scissor (matches Skia's pipeline config). */
    vkCmdSetViewport(cmd, 0, 1, &viewport);
    vkCmdSetScissor(cmd, 0, 1, &scissor);
    /* Blend constants are dynamic state — must be set or undefined behavior
     * when CONSTANT_COLOR factor is used. Set even when not actively used to
     * keep validation happy. */
    float bc[4] = { cfg->blend_constant[0], cfg->blend_constant[1],
                    cfg->blend_constant[2], cfg->blend_constant[3] };
    if (!cfg->use_blend_constant && bc[0] == 0 && bc[1] == 0 && bc[2] == 0 && bc[3] == 0) {
        /* default neutral value to avoid undefined behavior on unused dynamic state */
        bc[0] = bc[1] = bc[2] = bc[3] = 0.5f;
    }
    vkCmdSetBlendConstants(cmd, bc);

    if (cfg->indices && cfg->index_count > 0) {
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
        /* Two-pass test: pass-1 clears + draws first `load_split` verts;
         * pass-2 uses LOAD_OP_LOAD + draws the remainder. */
        vkCmdDraw(cmd, cfg->load_split, 1, 0, 0);
        vkCmdEndRenderPass(cmd);

        /* Build a second render pass that LOADs the color attachment instead
         * of clearing it. Other attachments are unused for our cases. */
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
        VkRenderPass rp_load;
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
        /* Re-bind pipeline + push constants — render pass instance change. */
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
        vkCmdBindVertexBuffers(cmd, 0, 1, &vbuf, &offset);
        vkCmdPushConstants(cmd, layout,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
            0, cfg->use_xform ? 72 : 24, pc_data);
        vkCmdDraw(cmd, cfg->vert_count - cfg->load_split, 1, cfg->load_split, 0);
        vkCmdEndRenderPass(cmd);
        /* Note: rp_load leaks until queue idle wait — accepted in this probe. */
        (void)rp_load;
    } else if (cfg->midpass_split > 0 && cfg->midpass_split < cfg->vert_count) {
        /* Mid-pass dynamic state change. Draw split-1 verts; vkCmdSetScissor
         * to cfg's scissor rect; optionally vkCmdSetViewport to half-size;
         * draw the rest. All in one render pass. */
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
        /* vkCmdDrawIndirect: draw params live in a buffer. Output ≡ direct draw. */
        uint32_t dic[4] = { (uint32_t)cfg->vert_count, 1, 0, 0 }; /* VkDrawIndirectCommand */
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

    /* Copy result to staging buffer */
    VkImage src_img = (cfg->msaa > 0) ? resolve_img : color_img;

    VkBufferImageCopy copy_region = {
        .imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 },
        .imageExtent = { w, h, 1 },
    };
    vkCmdCopyImageToBuffer(cmd, src_img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           staging_buf, 1, &copy_region);

    vkEndCommandBuffer(cmd);

    /* Submit and wait */
    VkSubmitInfo submit = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .commandBufferCount = 1, .pCommandBuffers = &cmd,
    };
    vkQueueSubmit(ctx->queue, 1, &submit, VK_NULL_HANDLE);
    vkQueueWaitIdle(ctx->queue);

    /* Read back pixels */
    void *mapped;
    vkMapMemory(ctx->device, readback_mem, 0, *out_size, 0, &mapped);
    void *pixels = malloc(*out_size);
    memcpy(pixels, mapped, *out_size);
    vkUnmapMemory(ctx->device, readback_mem);

    /* Cleanup */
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
    vkDestroyRenderPass(ctx->device, rp, NULL);
    vkDestroyImageView(ctx->device, color_view, NULL);
    vkDestroyImage(ctx->device, color_img, NULL);
    vkFreeMemory(ctx->device, color_mem, NULL);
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
    vkDestroyShaderModule(ctx->device, vert_mod, NULL);
    vkDestroyShaderModule(ctx->device, frag_mod, NULL);
    vkFreeCommandBuffers(ctx->device, pool, 1, &cmd);
    vkDestroyCommandPool(ctx->device, pool, NULL);

    return pixels;
}
