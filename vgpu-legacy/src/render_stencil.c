/* Stencil-clip 2D mask test: two draws in a single render pass.
 *
 *   Pass 1: write stencil = ref in the masked region (color writes disabled).
 *   Pass 2: draw colored content with stencil EQ ref (only fragments inside
 *           the mask shape produce color).
 *
 * Both passes share one MSAA color attachment + one D24S8 depth/stencil
 * attachment. The vertex buffer carries mask vertices first then content
 * vertices; mask_count splits the two draws. */

#include "render.h"
#include "util.h"
#include <stdlib.h>
#include <string.h>

static VkFormat pick_fmt_s(PixelFormat f) {
    return f == FMT_FLOAT ? VK_FORMAT_R32G32B32A32_SFLOAT : VK_FORMAT_R8G8B8A8_UNORM;
}
static int pixel_size_s(PixelFormat f) { return f == FMT_FLOAT ? 16 : 4; }
static VkSampleCountFlagBits pick_samples_s(int msaa) {
    if (msaa == 8) return VK_SAMPLE_COUNT_8_BIT;
    if (msaa == 4) return VK_SAMPLE_COUNT_4_BIT;
    if (msaa == 2) return VK_SAMPLE_COUNT_2_BIT;
    return VK_SAMPLE_COUNT_1_BIT;
}

static VkImage mk_image_s(VGPUContext *ctx, int w, int h, VkFormat fmt,
                          VkSampleCountFlagBits samples,
                          VkImageUsageFlags usage, VkDeviceMemory *mem) {
    VkImageCreateInfo info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = fmt,
        .extent = { w, h, 1 },
        .mipLevels = 1, .arrayLayers = 1,
        .samples = samples,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = usage,
    };
    VkImage img;
    if (vkCreateImage(ctx->device, &info, NULL, &img) != VK_SUCCESS)
        die("vkCreateImage failed");
    VkMemoryRequirements req;
    vkGetImageMemoryRequirements(ctx->device, img, &req);
    int mi = vgpu_find_memory(ctx, req.memoryTypeBits,
                              VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (mi < 0) die("no memory for image");
    VkMemoryAllocateInfo alloc = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = req.size, .memoryTypeIndex = mi,
    };
    if (vkAllocateMemory(ctx->device, &alloc, NULL, mem) != VK_SUCCESS)
        die("vkAllocateMemory failed");
    vkBindImageMemory(ctx->device, img, *mem, 0);
    return img;
}

static VkBuffer mk_buf_s(VGPUContext *ctx, VkDeviceSize size,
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
        .allocationSize = req.size, .memoryTypeIndex = mi,
    };
    if (vkAllocateMemory(ctx->device, &alloc, NULL, mem) != VK_SUCCESS)
        die("vkAllocateMemory failed");
    vkBindBufferMemory(ctx->device, buf, *mem, 0);
    return buf;
}

static VkShaderModule load_sh_s(VGPUContext *ctx, const char *path) {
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

static VkBuffer upload_verts_s(VGPUContext *ctx, const Vertex *verts,
                               int count, VkDeviceMemory *buf_mem,
                               VkCommandPool pool) {
    VkDeviceSize size = count * sizeof(Vertex);
    VkDeviceMemory staging_mem;
    VkBuffer staging = mk_buf_s(ctx, size,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &staging_mem);
    void *mapped;
    vkMapMemory(ctx->device, staging_mem, 0, size, 0, &mapped);
    memcpy(mapped, verts, size);
    vkUnmapMemory(ctx->device, staging_mem);
    VkBuffer vbuf = mk_buf_s(ctx, size,
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, buf_mem);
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

void *render_test_stencil_clip(VGPUContext *ctx, const RenderConfig *cfg,
                               int mask_count, int stencil_ref,
                               size_t *out_size) {
    if (mask_count <= 0 || mask_count > cfg->vert_count)
        die("invalid mask_count %d (vert_count=%d)", mask_count, cfg->vert_count);

    VkFormat fmt = pick_fmt_s(cfg->format);
    VkSampleCountFlagBits samples = pick_samples_s(cfg->msaa);
    int bpp = pixel_size_s(cfg->format);
    int w = cfg->width, h = cfg->height;
    *out_size = w * h * bpp;

    VkDeviceMemory color_mem, resolve_mem, ds_mem, readback_mem;
    VkImage color_img = mk_image_s(ctx, w, h, fmt, samples,
        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
        &color_mem);
    VkImage resolve_img = VK_NULL_HANDLE;
    if (cfg->msaa > 0) {
        resolve_img = mk_image_s(ctx, w, h, fmt, VK_SAMPLE_COUNT_1_BIT,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
            &resolve_mem);
    }
    VkFormat ds_fmt = VK_FORMAT_D24_UNORM_S8_UINT;
    VkImage ds_img = mk_image_s(ctx, w, h, ds_fmt, samples,
        VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, &ds_mem);

    VkBuffer staging_buf = mk_buf_s(ctx, *out_size,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &readback_mem);

    /* Image views */
    VkImageViewCreateInfo iv = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = fmt,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
    };
    iv.image = color_img;
    VkImageView color_view; vkCreateImageView(ctx->device, &iv, NULL, &color_view);
    VkImageView resolve_view = VK_NULL_HANDLE;
    if (resolve_img) {
        iv.image = resolve_img;
        vkCreateImageView(ctx->device, &iv, NULL, &resolve_view);
    }
    VkImageViewCreateInfo dsiv = iv;
    dsiv.image = ds_img;
    dsiv.format = ds_fmt;
    dsiv.subresourceRange.aspectMask =
        VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
    VkImageView ds_view; vkCreateImageView(ctx->device, &dsiv, NULL, &ds_view);

    /* Render pass: color + (optional resolve) + ds */
    VkAttachmentDescription atts[3];
    int n_atts = 0;
    int color_idx = 0, resolve_idx = -1, ds_idx;
    atts[n_atts++] = (VkAttachmentDescription){
        .format = fmt, .samples = samples,
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
        .storeOp = (cfg->msaa > 0) ? VK_ATTACHMENT_STORE_OP_DONT_CARE
                                   : VK_ATTACHMENT_STORE_OP_STORE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
        .finalLayout = (cfg->msaa > 0) ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL
                                       : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
    };
    if (cfg->msaa > 0) {
        resolve_idx = n_atts;
        atts[n_atts++] = (VkAttachmentDescription){
            .format = fmt, .samples = VK_SAMPLE_COUNT_1_BIT,
            .loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        };
    }
    ds_idx = n_atts;
    atts[n_atts++] = (VkAttachmentDescription){
        .format = ds_fmt, .samples = samples,
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
        .storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
        .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
        .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
        .finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
    };
    VkAttachmentReference c_ref = { color_idx, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    VkAttachmentReference r_ref = { resolve_idx >= 0 ? resolve_idx : 0,
                                    VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    VkAttachmentReference d_ref = { ds_idx, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL };
    VkSubpassDescription sub = {
        .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
        .colorAttachmentCount = 1, .pColorAttachments = &c_ref,
        .pResolveAttachments = (cfg->msaa > 0) ? &r_ref : NULL,
        .pDepthStencilAttachment = &d_ref,
    };
    VkRenderPassCreateInfo rpi = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
        .attachmentCount = n_atts, .pAttachments = atts,
        .subpassCount = 1, .pSubpasses = &sub,
    };
    VkRenderPass rp; vkCreateRenderPass(ctx->device, &rpi, NULL, &rp);

    /* Framebuffer */
    VkImageView fb_views[3]; int fbc = 0;
    fb_views[fbc++] = color_view;
    if (resolve_img) fb_views[fbc++] = resolve_view;
    fb_views[fbc++] = ds_view;
    VkFramebufferCreateInfo fbi = {
        .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
        .renderPass = rp,
        .attachmentCount = fbc, .pAttachments = fb_views,
        .width = w, .height = h, .layers = 1,
    };
    VkFramebuffer fb; vkCreateFramebuffer(ctx->device, &fbi, NULL, &fb);

    /* Common pipeline state */
    VkShaderModule vert_mod = load_sh_s(ctx, cfg->vert_spv);
    VkShaderModule frag_mod = load_sh_s(ctx, cfg->frag_spv);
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

    /* Mask pipeline: write stencil = ref, no color writes. */
    VkPipelineColorBlendAttachmentState mask_blend = { .colorWriteMask = 0 };
    VkPipelineColorBlendStateCreateInfo mask_cb = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
        .attachmentCount = 1, .pAttachments = &mask_blend,
    };
    VkPipelineDepthStencilStateCreateInfo mask_ds = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
        .stencilTestEnable = VK_TRUE,
    };
    /* Map cfg->stencil_pass_op → Vulkan stencil op. */
    VkStencilOp pass_op_vk;
    switch (cfg->stencil_pass_op) {
    case STENCIL_OP_INCR_CLAMP: pass_op_vk = VK_STENCIL_OP_INCREMENT_AND_CLAMP; break;
    case STENCIL_OP_DECR_CLAMP: pass_op_vk = VK_STENCIL_OP_DECREMENT_AND_CLAMP; break;
    case STENCIL_OP_INVERT:     pass_op_vk = VK_STENCIL_OP_INVERT;              break;
    case STENCIL_OP_INCR_WRAP:  pass_op_vk = VK_STENCIL_OP_INCREMENT_AND_WRAP;  break;
    case STENCIL_OP_DECR_WRAP:  pass_op_vk = VK_STENCIL_OP_DECREMENT_AND_WRAP;  break;
    case STENCIL_OP_ZERO:       pass_op_vk = VK_STENCIL_OP_ZERO;                break;
    case STENCIL_OP_KEEP:       pass_op_vk = VK_STENCIL_OP_KEEP;                break;
    case STENCIL_OP_REPLACE:
    default:                    pass_op_vk = VK_STENCIL_OP_REPLACE;             break;
    }
    mask_ds.front.compareOp    = VK_COMPARE_OP_ALWAYS;
    mask_ds.front.passOp       = pass_op_vk;
    mask_ds.front.failOp       = VK_STENCIL_OP_KEEP;
    mask_ds.front.depthFailOp  = VK_STENCIL_OP_KEEP;
    mask_ds.front.compareMask  = 0xff;
    mask_ds.front.writeMask    = cfg->stencil_write_mask > 0 ? (uint32_t)cfg->stencil_write_mask : 0xff;
    mask_ds.front.reference    = (uint32_t)stencil_ref;
    mask_ds.back = mask_ds.front;
    /* Per-face stencil: if cfg->stencil_back_pass_op set (1-based to distinguish
     * from default 0 = mirror front), override back face's passOp. Used by Skia
     * for non-zero fill rule (CW=DECR, CCW=INCR in one draw). */
    if (cfg->stencil_back_pass_op > 0) {
        int back_idx = cfg->stencil_back_pass_op - 1;
        VkStencilOp back_op_vk;
        switch (back_idx) {
        case STENCIL_OP_INCR_CLAMP: back_op_vk = VK_STENCIL_OP_INCREMENT_AND_CLAMP; break;
        case STENCIL_OP_DECR_CLAMP: back_op_vk = VK_STENCIL_OP_DECREMENT_AND_CLAMP; break;
        case STENCIL_OP_INVERT:     back_op_vk = VK_STENCIL_OP_INVERT;              break;
        case STENCIL_OP_INCR_WRAP:  back_op_vk = VK_STENCIL_OP_INCREMENT_AND_WRAP;  break;
        case STENCIL_OP_DECR_WRAP:  back_op_vk = VK_STENCIL_OP_DECREMENT_AND_WRAP;  break;
        case STENCIL_OP_ZERO:       back_op_vk = VK_STENCIL_OP_ZERO;                break;
        case STENCIL_OP_KEEP:       back_op_vk = VK_STENCIL_OP_KEEP;                break;
        case STENCIL_OP_REPLACE:
        default:                    back_op_vk = VK_STENCIL_OP_REPLACE;             break;
        }
        mask_ds.back.passOp = back_op_vk;
    }

    /* Content pipeline: stencil_test EQ ref, full color writes. */
    VkPipelineColorBlendAttachmentState content_blend = { .colorWriteMask = 0xF };
    VkPipelineColorBlendStateCreateInfo content_cb = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
        .attachmentCount = 1, .pAttachments = &content_blend,
    };
    VkPipelineDepthStencilStateCreateInfo content_ds = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
        .stencilTestEnable = VK_TRUE,
    };
    VkCompareOp cmp_op_vk;
    switch (cfg->stencil_cmp_op) {
    case STENCIL_CMP_NOTEQUAL: cmp_op_vk = VK_COMPARE_OP_NOT_EQUAL;        break;
    case STENCIL_CMP_LESS:     cmp_op_vk = VK_COMPARE_OP_LESS;             break;
    case STENCIL_CMP_GREATER:  cmp_op_vk = VK_COMPARE_OP_GREATER;          break;
    case STENCIL_CMP_LEQUAL:   cmp_op_vk = VK_COMPARE_OP_LESS_OR_EQUAL;    break;
    case STENCIL_CMP_GEQUAL:   cmp_op_vk = VK_COMPARE_OP_GREATER_OR_EQUAL; break;
    case STENCIL_CMP_NEVER:    cmp_op_vk = VK_COMPARE_OP_NEVER;            break;
    case STENCIL_CMP_ALWAYS:   cmp_op_vk = VK_COMPARE_OP_ALWAYS;           break;
    case STENCIL_CMP_EQUAL:
    default:                   cmp_op_vk = VK_COMPARE_OP_EQUAL;            break;
    }
    uint32_t compare_mask = cfg->stencil_compare_mask ? (uint32_t)cfg->stencil_compare_mask : 0xff;
    content_ds.front.compareOp    = cmp_op_vk;
    content_ds.front.passOp       = VK_STENCIL_OP_KEEP;
    content_ds.front.failOp       = VK_STENCIL_OP_KEEP;
    content_ds.front.depthFailOp  = VK_STENCIL_OP_KEEP;
    content_ds.front.compareMask  = compare_mask;
    content_ds.front.writeMask    = 0;
    content_ds.front.reference    = (uint32_t)stencil_ref;
    content_ds.back = content_ds.front;
    /* Mask pipeline keeps full compareMask so REPLACE/INCR etc. work normally. */
    mask_ds.front.compareMask = 0xff;
    mask_ds.back.compareMask = 0xff;

    VkPushConstantRange pc_range = {
        .stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        .offset = 0, .size = 24,
    };
    VkPipelineLayoutCreateInfo pli = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .pushConstantRangeCount = 1, .pPushConstantRanges = &pc_range,
    };
    VkPipelineLayout layout; vkCreatePipelineLayout(ctx->device, &pli, NULL, &layout);

    VkGraphicsPipelineCreateInfo gpis[2] = {
        { .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
          .stageCount = 2, .pStages = stages,
          .pVertexInputState = &vi, .pInputAssemblyState = &ia,
          .pViewportState = &vp, .pRasterizationState = &rs,
          .pMultisampleState = &ms, .pColorBlendState = &mask_cb,
          .pDepthStencilState = &mask_ds,
          .layout = layout, .renderPass = rp },
        { .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
          .stageCount = 2, .pStages = stages,
          .pVertexInputState = &vi, .pInputAssemblyState = &ia,
          .pViewportState = &vp, .pRasterizationState = &rs,
          .pMultisampleState = &ms, .pColorBlendState = &content_cb,
          .pDepthStencilState = &content_ds,
          .layout = layout, .renderPass = rp },
    };
    VkPipeline pipes[2];
    if (vkCreateGraphicsPipelines(ctx->device, VK_NULL_HANDLE, 2, gpis, NULL, pipes) != VK_SUCCESS)
        die("vkCreateGraphicsPipelines failed");

    VkCommandPoolCreateInfo cpi = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .queueFamilyIndex = ctx->queue_family,
    };
    VkCommandPool pool; vkCreateCommandPool(ctx->device, &cpi, NULL, &pool);

    VkDeviceMemory vbuf_mem;
    VkBuffer vbuf = upload_verts_s(ctx, cfg->verts, cfg->vert_count, &vbuf_mem, pool);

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

    VkClearValue clears[3];
    int ci = 0;
    float cr = cfg->clear.r, cg = cfg->clear.g, cb_ = cfg->clear.b, ca = cfg->clear.a;
    if (cr == 0 && cg == 0 && cb_ == 0 && ca == 0) ca = 1.0f;
    clears[ci++].color = (VkClearColorValue){{ cr, cg, cb_, ca }};
    if (resolve_img) clears[ci++].color = (VkClearColorValue){{ cr, cg, cb_, ca }};
    clears[ci++].depthStencil = (VkClearDepthStencilValue){ 1.0f, 0 };
    VkRenderPassBeginInfo rpb = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
        .renderPass = rp, .framebuffer = fb,
        .renderArea = { {0,0}, {w,h} },
        .clearValueCount = ci, .pClearValues = clears,
    };
    vkCmdBeginRenderPass(cmd, &rpb, VK_SUBPASS_CONTENTS_INLINE);

    float pc_data[6] = { (float)w, (float)h, 1, 1, 1, 1 };
    vkCmdPushConstants(cmd, layout,
        VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        0, 24, pc_data);

    VkDeviceSize voff = 0;
    vkCmdBindVertexBuffers(cmd, 0, 1, &vbuf, &voff);

    /* Pass 1: write stencil. Repeat for INCR/DECR scenarios to drive
     * stencil from clear value through multiple steps. */
    int mask_repeat = cfg->stencil_mask_repeat > 0 ? cfg->stencil_mask_repeat : 1;
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipes[0]);
    for (int r = 0; r < mask_repeat; r++)
        vkCmdDraw(cmd, mask_count, 1, 0, 0);

    /* Pass 2: draw content masked by stencil */
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipes[1]);
    vkCmdDraw(cmd, cfg->vert_count - mask_count, 1, mask_count, 0);

    vkCmdEndRenderPass(cmd);

    /* Copy to staging */
    VkImage src_img = (cfg->msaa > 0) ? resolve_img : color_img;
    VkBufferImageCopy region = {
        .imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 },
        .imageExtent = { w, h, 1 },
    };
    vkCmdCopyImageToBuffer(cmd, src_img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           staging_buf, 1, &region);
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
    vkDestroyPipeline(ctx->device, pipes[0], NULL);
    vkDestroyPipeline(ctx->device, pipes[1], NULL);
    vkDestroyPipelineLayout(ctx->device, layout, NULL);
    vkDestroyFramebuffer(ctx->device, fb, NULL);
    vkDestroyRenderPass(ctx->device, rp, NULL);
    vkDestroyImageView(ctx->device, color_view, NULL);
    vkDestroyImageView(ctx->device, ds_view, NULL);
    vkDestroyImage(ctx->device, color_img, NULL);
    vkFreeMemory(ctx->device, color_mem, NULL);
    vkDestroyImage(ctx->device, ds_img, NULL);
    vkFreeMemory(ctx->device, ds_mem, NULL);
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
