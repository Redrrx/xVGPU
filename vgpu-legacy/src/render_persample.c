/* Render an MSAA test and extract a single sample slot, bypassing resolve.
 *
 * Two-subpass render pass:
 *   Subpass 0: draw triangles to MS color attachment.
 *   Subpass 1: full-screen triangle reads MS attachment as input attachment,
 *              writes one selected sample to a single-sample output attachment.
 *
 * The single-sample output is then copied to a host-visible buffer.
 * This gives the per-sample value with NO resolve averaging — exactly what
 * the rasterizer/IPA produced for that sample slot. */

#include "render.h"
#include "util.h"
#include <stdlib.h>
#include <string.h>

/* Local helpers (same shapes as in render.c, kept private to this file
 * because each compilation unit owns its own image/buffer plumbing). */

static VkFormat pick_format_ps(PixelFormat f) {
    return f == FMT_FLOAT ? VK_FORMAT_R32G32B32A32_SFLOAT : VK_FORMAT_R8G8B8A8_UNORM;
}
static int pixel_size_ps(PixelFormat f) { return f == FMT_FLOAT ? 16 : 4; }

static VkSampleCountFlagBits pick_samples_ps(int msaa) {
    if (msaa == 8) return VK_SAMPLE_COUNT_8_BIT;
    if (msaa == 4) return VK_SAMPLE_COUNT_4_BIT;
    if (msaa == 2) return VK_SAMPLE_COUNT_2_BIT;
    return VK_SAMPLE_COUNT_1_BIT;
}

static VkImage create_image_ps(VGPUContext *ctx, int w, int h, VkFormat fmt,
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

static VkBuffer create_buffer_ps(VGPUContext *ctx, VkDeviceSize size,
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

static VkShaderModule load_shader_ps(VGPUContext *ctx, const char *path) {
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

static VkBuffer upload_vertices_ps(VGPUContext *ctx, const Vertex *verts,
                                   int count, VkDeviceMemory *buf_mem,
                                   VkCommandPool pool) {
    VkDeviceSize size = count * sizeof(Vertex);
    VkDeviceMemory staging_mem;
    VkBuffer staging = create_buffer_ps(ctx, size,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &staging_mem);
    void *mapped;
    vkMapMemory(ctx->device, staging_mem, 0, size, 0, &mapped);
    memcpy(mapped, verts, size);
    vkUnmapMemory(ctx->device, staging_mem);

    VkBuffer vbuf = create_buffer_ps(ctx, size,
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

void *render_test_per_sample(VGPUContext *ctx, const RenderConfig *cfg,
                             int sample_index, size_t *out_size) {
    if (cfg->msaa <= 1) die("--sample requires --msaa 4 or 8");
    if (sample_index < 0 || sample_index >= cfg->msaa)
        die("sample_index out of range");

    VkFormat fmt = pick_format_ps(cfg->format);
    VkSampleCountFlagBits samples = pick_samples_ps(cfg->msaa);
    int bpp = pixel_size_ps(cfg->format);
    int w = cfg->width, h = cfg->height;
    *out_size = w * h * bpp;

    /* MS color image: COLOR_ATTACHMENT + INPUT_ATTACHMENT (read in subpass 1) */
    VkDeviceMemory ms_mem, single_mem, readback_mem;
    VkImage ms_img = create_image_ps(ctx, w, h, fmt, samples,
        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT,
        &ms_mem);

    /* Single-sample output for chosen sample slot */
    VkImage single_img = create_image_ps(ctx, w, h, fmt, VK_SAMPLE_COUNT_1_BIT,
        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
        &single_mem);

    VkBuffer staging_buf = create_buffer_ps(ctx, *out_size,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &readback_mem);

    /* Image views */
    VkImageViewCreateInfo iv_info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = fmt,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
    };
    iv_info.image = ms_img;
    VkImageView ms_view;
    vkCreateImageView(ctx->device, &iv_info, NULL, &ms_view);

    iv_info.image = single_img;
    VkImageView single_view;
    vkCreateImageView(ctx->device, &iv_info, NULL, &single_view);

    /* Render pass with two subpasses */
    VkAttachmentDescription atts[2] = {
        { /* 0: MS color */
            .format = fmt, .samples = samples,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
        },
        { /* 1: single-sample output */
            .format = fmt, .samples = VK_SAMPLE_COUNT_1_BIT,
            .loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        },
    };
    VkAttachmentReference ms_color_ref = { 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    VkAttachmentReference ms_input_ref = { 0, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };
    VkAttachmentReference single_color_ref = { 1, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };

    VkSubpassDescription subs[2] = {
        { /* subpass 0: draw to MS */
            .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
            .colorAttachmentCount = 1,
            .pColorAttachments = &ms_color_ref,
        },
        { /* subpass 1: extract sample N to single-sample */
            .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
            .inputAttachmentCount = 1,
            .pInputAttachments = &ms_input_ref,
            .colorAttachmentCount = 1,
            .pColorAttachments = &single_color_ref,
        },
    };

    /* Subpass 0 finishes color writes before subpass 1 reads as input */
    VkSubpassDependency dep = {
        .srcSubpass = 0, .dstSubpass = 1,
        .srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
        .dstStageMask = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
        .srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
        .dstAccessMask = VK_ACCESS_INPUT_ATTACHMENT_READ_BIT,
        .dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT,
    };

    VkRenderPassCreateInfo rp_info = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
        .attachmentCount = 2, .pAttachments = atts,
        .subpassCount = 2, .pSubpasses = subs,
        .dependencyCount = 1, .pDependencies = &dep,
    };
    VkRenderPass rp;
    if (vkCreateRenderPass(ctx->device, &rp_info, NULL, &rp) != VK_SUCCESS)
        die("vkCreateRenderPass failed");

    /* Framebuffer */
    VkImageView fb_views[2] = { ms_view, single_view };
    VkFramebufferCreateInfo fb_info = {
        .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
        .renderPass = rp,
        .attachmentCount = 2, .pAttachments = fb_views,
        .width = w, .height = h, .layers = 1,
    };
    VkFramebuffer fb;
    if (vkCreateFramebuffer(ctx->device, &fb_info, NULL, &fb) != VK_SUCCESS)
        die("vkCreateFramebuffer failed");

    /* Descriptor for input attachment in extract pass */
    VkDescriptorSetLayoutBinding dsl_bind = {
        .binding = 0,
        .descriptorType = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT,
        .descriptorCount = 1,
        .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
    };
    VkDescriptorSetLayoutCreateInfo dsl_info = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .bindingCount = 1, .pBindings = &dsl_bind,
    };
    VkDescriptorSetLayout dsl;
    vkCreateDescriptorSetLayout(ctx->device, &dsl_info, NULL, &dsl);

    VkDescriptorPoolSize pool_size = {
        .type = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT,
        .descriptorCount = 1,
    };
    VkDescriptorPoolCreateInfo dp_info = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .maxSets = 1,
        .poolSizeCount = 1, .pPoolSizes = &pool_size,
    };
    VkDescriptorPool dpool;
    vkCreateDescriptorPool(ctx->device, &dp_info, NULL, &dpool);

    VkDescriptorSetAllocateInfo ds_alloc = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool = dpool,
        .descriptorSetCount = 1, .pSetLayouts = &dsl,
    };
    VkDescriptorSet dset;
    vkAllocateDescriptorSets(ctx->device, &ds_alloc, &dset);

    VkDescriptorImageInfo dii = {
        .imageView = ms_view,
        .imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
    };
    VkWriteDescriptorSet dw = {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = dset, .dstBinding = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT,
        .pImageInfo = &dii,
    };
    vkUpdateDescriptorSets(ctx->device, 1, &dw, 0, NULL);

    /* Pipelines: draw (subpass 0) and extract (subpass 1) */
    VkShaderModule vert_mod  = load_shader_ps(ctx, cfg->vert_spv);
    VkShaderModule frag_mod  = load_shader_ps(ctx, cfg->frag_spv);
    VkShaderModule ex_vert   = load_shader_ps(ctx, "shaders/extract.vert.spv");
    VkShaderModule ex_frag   = load_shader_ps(ctx, "shaders/extract.frag.spv");

    /* --- Draw pipeline (subpass 0) --- */
    VkPipelineShaderStageCreateInfo draw_stages[2] = {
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
    VkPipelineVertexInputStateCreateInfo vi_draw = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
        .vertexBindingDescriptionCount = 1, .pVertexBindingDescriptions = &vb_bind,
        .vertexAttributeDescriptionCount = 2, .pVertexAttributeDescriptions = vb_attrs,
    };
    VkPrimitiveTopology vk_topo = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    switch (cfg->topology) {
        case PRIM_LINE_LIST:  vk_topo = VK_PRIMITIVE_TOPOLOGY_LINE_LIST;  break;
        case PRIM_LINE_STRIP: vk_topo = VK_PRIMITIVE_TOPOLOGY_LINE_STRIP; break;
        case PRIM_POINT_LIST: vk_topo = VK_PRIMITIVE_TOPOLOGY_POINT_LIST; break;
        default:              vk_topo = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    }
    VkPipelineInputAssemblyStateCreateInfo ia = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
        .topology = vk_topo,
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
        .lineWidth = (cfg->line_width > 0.0f) ? cfg->line_width : 1.0f,
    };
    VkPipelineMultisampleStateCreateInfo ms_draw = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
        .rasterizationSamples = samples,
        .alphaToCoverageEnable = cfg->alpha_to_coverage ? VK_TRUE : VK_FALSE,
    };
    VkPipelineColorBlendAttachmentState blend_att = {
        .blendEnable = VK_FALSE, .colorWriteMask = 0xF,
    };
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
    VkPushConstantRange draw_pc_range = {
        .stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        .offset = 0, .size = 24,
    };
    VkPipelineLayoutCreateInfo draw_layout_info = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .pushConstantRangeCount = 1, .pPushConstantRanges = &draw_pc_range,
    };
    VkPipelineLayout draw_layout;
    vkCreatePipelineLayout(ctx->device, &draw_layout_info, NULL, &draw_layout);

    VkGraphicsPipelineCreateInfo draw_pipe = {
        .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
        .stageCount = 2, .pStages = draw_stages,
        .pVertexInputState = &vi_draw,
        .pInputAssemblyState = &ia,
        .pViewportState = &vp,
        .pRasterizationState = &rs,
        .pMultisampleState = &ms_draw,
        .pColorBlendState = &cb,
        .layout = draw_layout,
        .renderPass = rp,
        .subpass = 0,
    };

    /* --- Extract pipeline (subpass 1) --- */
    VkPipelineShaderStageCreateInfo ex_stages[2] = {
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_VERTEX_BIT, .module = ex_vert, .pName = "main" },
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_FRAGMENT_BIT, .module = ex_frag, .pName = "main" },
    };
    VkPipelineVertexInputStateCreateInfo vi_ex = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
    };
    VkPipelineMultisampleStateCreateInfo ms_ex = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
        .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
    };
    VkPushConstantRange ex_pc_range = {
        .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT, .offset = 0, .size = 4,
    };
    VkPipelineLayoutCreateInfo ex_layout_info = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .setLayoutCount = 1, .pSetLayouts = &dsl,
        .pushConstantRangeCount = 1, .pPushConstantRanges = &ex_pc_range,
    };
    VkPipelineLayout ex_layout;
    vkCreatePipelineLayout(ctx->device, &ex_layout_info, NULL, &ex_layout);

    VkGraphicsPipelineCreateInfo ex_pipe = {
        .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
        .stageCount = 2, .pStages = ex_stages,
        .pVertexInputState = &vi_ex,
        .pInputAssemblyState = &ia,
        .pViewportState = &vp,
        .pRasterizationState = &rs,
        .pMultisampleState = &ms_ex,
        .pColorBlendState = &cb,
        .layout = ex_layout,
        .renderPass = rp,
        .subpass = 1,
    };

    VkPipeline pipes[2];
    VkGraphicsPipelineCreateInfo all[2] = { draw_pipe, ex_pipe };
    if (vkCreateGraphicsPipelines(ctx->device, VK_NULL_HANDLE, 2, all, NULL, pipes) != VK_SUCCESS)
        die("vkCreateGraphicsPipelines failed");

    /* Command pool / buffer */
    VkCommandPoolCreateInfo cpi = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .queueFamilyIndex = ctx->queue_family,
    };
    VkCommandPool pool;
    vkCreateCommandPool(ctx->device, &cpi, NULL, &pool);

    VkDeviceMemory vbuf_mem;
    VkBuffer vbuf = upload_vertices_ps(ctx, cfg->verts, cfg->vert_count, &vbuf_mem, pool);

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

    VkClearValue clears[2] = {
        { .color = {{ 0, 0, 0, 1 }} },
        { .color = {{ 0, 0, 0, 1 }} },
    };
    VkRenderPassBeginInfo rpb = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
        .renderPass = rp, .framebuffer = fb,
        .renderArea = { {0,0}, {w,h} },
        .clearValueCount = 2, .pClearValues = clears,
    };
    vkCmdBeginRenderPass(cmd, &rpb, VK_SUBPASS_CONTENTS_INLINE);

    /* Subpass 0: draw */
    float pc_data[6] = { (float)w, (float)h, 1, 1, 1, 1 };
    vkCmdPushConstants(cmd, draw_layout,
        VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        0, 24, pc_data);
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipes[0]);
    VkDeviceSize voff = 0;
    vkCmdBindVertexBuffers(cmd, 0, 1, &vbuf, &voff);
    vkCmdDraw(cmd, cfg->vert_count, 1, 0, 0);

    /* Subpass 1: extract sample */
    vkCmdNextSubpass(cmd, VK_SUBPASS_CONTENTS_INLINE);
    int32_t sample_idx = sample_index;
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipes[1]);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, ex_layout,
                            0, 1, &dset, 0, NULL);
    vkCmdPushConstants(cmd, ex_layout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, 4, &sample_idx);
    vkCmdDraw(cmd, 3, 1, 0, 0);

    vkCmdEndRenderPass(cmd);

    /* Copy single-sample image to staging buffer */
    VkBufferImageCopy region = {
        .imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 },
        .imageExtent = { w, h, 1 },
    };
    vkCmdCopyImageToBuffer(cmd, single_img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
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

    /* Cleanup */
    vkDestroyBuffer(ctx->device, vbuf, NULL);
    vkFreeMemory(ctx->device, vbuf_mem, NULL);
    vkDestroyBuffer(ctx->device, staging_buf, NULL);
    vkFreeMemory(ctx->device, readback_mem, NULL);
    vkDestroyPipeline(ctx->device, pipes[0], NULL);
    vkDestroyPipeline(ctx->device, pipes[1], NULL);
    vkDestroyPipelineLayout(ctx->device, draw_layout, NULL);
    vkDestroyPipelineLayout(ctx->device, ex_layout, NULL);
    vkDestroyDescriptorPool(ctx->device, dpool, NULL);
    vkDestroyDescriptorSetLayout(ctx->device, dsl, NULL);
    vkDestroyFramebuffer(ctx->device, fb, NULL);
    vkDestroyRenderPass(ctx->device, rp, NULL);
    vkDestroyImageView(ctx->device, ms_view, NULL);
    vkDestroyImageView(ctx->device, single_view, NULL);
    vkDestroyImage(ctx->device, ms_img, NULL);
    vkFreeMemory(ctx->device, ms_mem, NULL);
    vkDestroyImage(ctx->device, single_img, NULL);
    vkFreeMemory(ctx->device, single_mem, NULL);
    vkDestroyShaderModule(ctx->device, vert_mod, NULL);
    vkDestroyShaderModule(ctx->device, frag_mod, NULL);
    vkDestroyShaderModule(ctx->device, ex_vert, NULL);
    vkDestroyShaderModule(ctx->device, ex_frag, NULL);
    vkFreeCommandBuffers(ctx->device, pool, 1, &cmd);
    vkDestroyCommandPool(ctx->device, pool, NULL);

    return pixels;
}
