/* Subpass self-dependency + input attachment test.
 *
 * Single render pass, single subpass, self-dependency on the color attachment.
 * Pass-1 draw writes color. vkCmdPipelineBarrier within the subpass (per the
 * self-dep) commits the write. Pass-2 draw reads the previous fragments via
 * subpassLoad() in the fragment shader and emits a custom blend.
 *
 * This is the Skia pattern for advanced globalCompositeOperation modes
 * (multiply, screen, overlay, darken, lighten, hue, saturation, etc.) on
 * Vulkan without VK_EXT_blend_operation_advanced. */

#include "render.h"
#include "util.h"
#include <stdlib.h>
#include <string.h>

/* Local copy of shader loader (file scope, like other render_*.c files). */
static VkShaderModule load_shader(VGPUContext *ctx, const char *path) {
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

void *render_test_dst_read(VGPUContext *ctx, const RenderConfig *cfg, size_t *out_size) {
    VkFormat fmt = VK_FORMAT_R8G8B8A8_UNORM;
    int w = cfg->width, h = cfg->height;
    *out_size = (size_t)w * h * 4;

    /* --- Color image (also input attachment) --- */
    VkImageCreateInfo color_ci = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = fmt,
        .extent = { w, h, 1 },
        .mipLevels = 1, .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT
               | VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT
               | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
    };
    VkImage color_img;
    if (vkCreateImage(ctx->device, &color_ci, NULL, &color_img) != VK_SUCCESS)
        die("color_img create failed");
    VkMemoryRequirements req;
    vkGetImageMemoryRequirements(ctx->device, color_img, &req);
    int mi = vgpu_find_memory(ctx, req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (mi < 0) die("no memory for color image");
    VkMemoryAllocateInfo mai = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = req.size, .memoryTypeIndex = mi,
    };
    VkDeviceMemory color_mem;
    vkAllocateMemory(ctx->device, &mai, NULL, &color_mem);
    vkBindImageMemory(ctx->device, color_img, color_mem, 0);
    VkImageViewCreateInfo iv_ci = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = color_img,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = fmt,
        .subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 },
    };
    VkImageView color_view;
    vkCreateImageView(ctx->device, &iv_ci, NULL, &color_view);

    /* --- Render pass: 1 subpass with self-dep, color is both color & input --- */
    VkAttachmentDescription att = {
        .format = fmt,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
        .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
        .finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
    };
    VkAttachmentReference color_ref = { 0, VK_IMAGE_LAYOUT_GENERAL };
    VkAttachmentReference input_ref = { 0, VK_IMAGE_LAYOUT_GENERAL };
    VkSubpassDescription sub = {
        .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
        .inputAttachmentCount = 1, .pInputAttachments = &input_ref,
        .colorAttachmentCount  = 1, .pColorAttachments = &color_ref,
    };
    VkSubpassDependency self_dep = {
        .srcSubpass = 0, .dstSubpass = 0,
        .srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
        .dstStageMask = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
        .srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
        .dstAccessMask = VK_ACCESS_INPUT_ATTACHMENT_READ_BIT,
        .dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT,
    };
    VkRenderPassCreateInfo rp_ci = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
        .attachmentCount = 1, .pAttachments = &att,
        .subpassCount = 1, .pSubpasses = &sub,
        .dependencyCount = 1, .pDependencies = &self_dep,
    };
    VkRenderPass rp;
    if (vkCreateRenderPass(ctx->device, &rp_ci, NULL, &rp) != VK_SUCCESS)
        die("renderpass create failed");

    VkFramebufferCreateInfo fb_ci = {
        .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
        .renderPass = rp,
        .attachmentCount = 1, .pAttachments = &color_view,
        .width = w, .height = h, .layers = 1,
    };
    VkFramebuffer fb;
    vkCreateFramebuffer(ctx->device, &fb_ci, NULL, &fb);

    /* --- Descriptor set: 1 input attachment binding --- */
    VkDescriptorSetLayoutBinding bind = {
        .binding = 0,
        .descriptorType = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT,
        .descriptorCount = 1,
        .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
    };
    VkDescriptorSetLayoutCreateInfo dsl_ci = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .bindingCount = 1, .pBindings = &bind,
    };
    VkDescriptorSetLayout dsl;
    vkCreateDescriptorSetLayout(ctx->device, &dsl_ci, NULL, &dsl);

    VkDescriptorPoolSize pool_sz = {
        .type = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, .descriptorCount = 1
    };
    VkDescriptorPoolCreateInfo dp_ci = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .maxSets = 1, .poolSizeCount = 1, .pPoolSizes = &pool_sz,
    };
    VkDescriptorPool dpool;
    vkCreateDescriptorPool(ctx->device, &dp_ci, NULL, &dpool);

    VkDescriptorSetAllocateInfo dsa = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool = dpool, .descriptorSetCount = 1, .pSetLayouts = &dsl,
    };
    VkDescriptorSet dset;
    vkAllocateDescriptorSets(ctx->device, &dsa, &dset);
    VkDescriptorImageInfo dii = {
        .imageView = color_view,
        .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
    };
    VkWriteDescriptorSet wr = {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = dset, .dstBinding = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT,
        .pImageInfo = &dii,
    };
    vkUpdateDescriptorSets(ctx->device, 1, &wr, 0, NULL);

    /* --- Pipelines: pass-1 normal interp, pass-2 dstread --- */
    /* Vertex input: position vec2 + color vec4 (same as Vertex struct). */
    VkVertexInputBindingDescription vib = { 0, sizeof(Vertex), VK_VERTEX_INPUT_RATE_VERTEX };
    VkVertexInputAttributeDescription via[2] = {
        { 0, 0, VK_FORMAT_R32G32_SFLOAT,       offsetof(Vertex, x) },
        { 1, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(Vertex, r) },
    };
    VkPipelineVertexInputStateCreateInfo vi = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
        .vertexBindingDescriptionCount = 1, .pVertexBindingDescriptions = &vib,
        .vertexAttributeDescriptionCount = 2, .pVertexAttributeDescriptions = via,
    };
    VkPipelineInputAssemblyStateCreateInfo ia = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
        .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
    };
    VkViewport vp_rect = { 0, 0, (float)w, (float)h, 0, 1 };
    VkRect2D sc_rect = { {0,0}, {w,h} };
    VkPipelineViewportStateCreateInfo vp_state = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
        .viewportCount = 1, .pViewports = &vp_rect,
        .scissorCount = 1, .pScissors = &sc_rect,
    };
    VkPipelineRasterizationStateCreateInfo rs = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
        .polygonMode = VK_POLYGON_MODE_FILL,
        .cullMode = VK_CULL_MODE_NONE,
        .frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE,
        .lineWidth = 1.0f,
    };
    VkPipelineMultisampleStateCreateInfo ms_state = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
        .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
    };
    VkPipelineColorBlendAttachmentState blend_att = { .colorWriteMask = 0xF };
    VkPipelineColorBlendStateCreateInfo cb = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
        .attachmentCount = 1, .pAttachments = &blend_att,
    };

    VkPushConstantRange pc_range = {
        .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
        .offset = 0, .size = 8,
    };
    /* Pipeline 1 layout: no descriptors. */
    VkPipelineLayoutCreateInfo pl1_ci = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .pushConstantRangeCount = 1, .pPushConstantRanges = &pc_range,
    };
    VkPipelineLayout layout1;
    vkCreatePipelineLayout(ctx->device, &pl1_ci, NULL, &layout1);
    /* Pipeline 2 layout: input attachment descriptor set. */
    VkPipelineLayoutCreateInfo pl2_ci = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .setLayoutCount = 1, .pSetLayouts = &dsl,
        .pushConstantRangeCount = 1, .pPushConstantRanges = &pc_range,
    };
    VkPipelineLayout layout2;
    vkCreatePipelineLayout(ctx->device, &pl2_ci, NULL, &layout2);

    /* Shader stages. Pipeline 1 uses interp shaders. Pipeline 2 uses dstread. */
    VkShaderModule vs1 = load_shader(ctx, "shaders/interp.vert.spv");
    VkShaderModule fs1 = load_shader(ctx, "shaders/interp.frag.spv");
    VkShaderModule vs2 = load_shader(ctx, "shaders/dstread.vert.spv");
    VkShaderModule fs2 = load_shader(ctx, "shaders/dstread.frag.spv");
    VkPipelineShaderStageCreateInfo stages1[2] = {
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_VERTEX_BIT,   .module = vs1, .pName = "main" },
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_FRAGMENT_BIT, .module = fs1, .pName = "main" },
    };
    VkPipelineShaderStageCreateInfo stages2[2] = {
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_VERTEX_BIT,   .module = vs2, .pName = "main" },
        { .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
          .stage = VK_SHADER_STAGE_FRAGMENT_BIT, .module = fs2, .pName = "main" },
    };
    VkGraphicsPipelineCreateInfo pipes[2] = {
        { .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
          .stageCount = 2, .pStages = stages1,
          .pVertexInputState = &vi, .pInputAssemblyState = &ia,
          .pViewportState = &vp_state, .pRasterizationState = &rs,
          .pMultisampleState = &ms_state, .pColorBlendState = &cb,
          .layout = layout1, .renderPass = rp, .subpass = 0 },
        { .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
          .stageCount = 2, .pStages = stages2,
          .pVertexInputState = &vi, .pInputAssemblyState = &ia,
          .pViewportState = &vp_state, .pRasterizationState = &rs,
          .pMultisampleState = &ms_state, .pColorBlendState = &cb,
          .layout = layout2, .renderPass = rp, .subpass = 0 },
    };
    VkPipeline pipeline[2];
    if (vkCreateGraphicsPipelines(ctx->device, VK_NULL_HANDLE, 2, pipes, NULL, pipeline) != VK_SUCCESS)
        die("pipeline create failed");

    /* --- Vertex buffer --- */
    size_t vsize = (size_t)cfg->vert_count * sizeof(Vertex);
    VkBufferCreateInfo bci = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = vsize, .usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
    };
    VkBuffer vbuf;
    vkCreateBuffer(ctx->device, &bci, NULL, &vbuf);
    VkMemoryRequirements vreq;
    vkGetBufferMemoryRequirements(ctx->device, vbuf, &vreq);
    int vmi = vgpu_find_memory(ctx, vreq.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    if (vmi < 0) die("no vbuf memory");
    VkMemoryAllocateInfo vmai = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = vreq.size, .memoryTypeIndex = vmi,
    };
    VkDeviceMemory vbuf_mem;
    vkAllocateMemory(ctx->device, &vmai, NULL, &vbuf_mem);
    vkBindBufferMemory(ctx->device, vbuf, vbuf_mem, 0);
    void *map;
    vkMapMemory(ctx->device, vbuf_mem, 0, vsize, 0, &map);
    memcpy(map, cfg->verts, vsize);
    vkUnmapMemory(ctx->device, vbuf_mem);

    /* --- Command buffer --- */
    VkCommandPool pool;
    VkCommandPoolCreateInfo cpi = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .queueFamilyIndex = ctx->queue_family,
    };
    vkCreateCommandPool(ctx->device, &cpi, NULL, &pool);
    VkCommandBufferAllocateInfo cbai = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = pool, .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };
    VkCommandBuffer cmd;
    vkAllocateCommandBuffers(ctx->device, &cbai, &cmd);
    VkCommandBufferBeginInfo cbi = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
    };
    vkBeginCommandBuffer(cmd, &cbi);

    VkClearValue cv = { .color = { .float32 = { 0.3f, 0.5f, 0.7f, 1.0f } } };
    VkRenderPassBeginInfo rpb = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
        .renderPass = rp, .framebuffer = fb,
        .renderArea = { {0,0}, {w,h} },
        .clearValueCount = 1, .pClearValues = &cv,
    };
    vkCmdBeginRenderPass(cmd, &rpb, VK_SUBPASS_CONTENTS_INLINE);

    /* Push constants used by both shaders (same layout). */
    float pc[2] = { (float)w, (float)h };
    vkCmdPushConstants(cmd, layout1, VK_SHADER_STAGE_VERTEX_BIT, 0, 8, pc);

    /* Pass-1: standard write. First 3 verts. */
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline[0]);
    VkDeviceSize voff = 0;
    vkCmdBindVertexBuffers(cmd, 0, 1, &vbuf, &voff);
    vkCmdDraw(cmd, 3, 1, 0, 0);

    /* Self-dependency barrier — flush write, enable input-attachment read. */
    VkMemoryBarrier mem_bar = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER,
        .srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
        .dstAccessMask = VK_ACCESS_INPUT_ATTACHMENT_READ_BIT,
    };
    vkCmdPipelineBarrier(cmd,
        VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
        VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
        VK_DEPENDENCY_BY_REGION_BIT,
        1, &mem_bar, 0, NULL, 0, NULL);

    /* Pass-2: dst-read. Bind descriptor set + dstread pipeline. */
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline[1]);
    vkCmdPushConstants(cmd, layout2, VK_SHADER_STAGE_VERTEX_BIT, 0, 8, pc);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS,
        layout2, 0, 1, &dset, 0, NULL);
    vkCmdDraw(cmd, cfg->vert_count - 3, 1, 3, 0);

    vkCmdEndRenderPass(cmd);

    /* --- Readback --- */
    VkBuffer staging;
    VkBufferCreateInfo sci = {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = *out_size, .usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT,
    };
    vkCreateBuffer(ctx->device, &sci, NULL, &staging);
    VkMemoryRequirements sreq;
    vkGetBufferMemoryRequirements(ctx->device, staging, &sreq);
    int smi = vgpu_find_memory(ctx, sreq.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    VkMemoryAllocateInfo smai = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = sreq.size, .memoryTypeIndex = smi,
    };
    VkDeviceMemory readback_mem;
    vkAllocateMemory(ctx->device, &smai, NULL, &readback_mem);
    vkBindBufferMemory(ctx->device, staging, readback_mem, 0);
    VkBufferImageCopy cp = {
        .imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 },
        .imageExtent = { w, h, 1 },
    };
    vkCmdCopyImageToBuffer(cmd, color_img,
        VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, staging, 1, &cp);

    vkEndCommandBuffer(cmd);
    VkSubmitInfo submit = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .commandBufferCount = 1, .pCommandBuffers = &cmd,
    };
    vkQueueSubmit(ctx->queue, 1, &submit, VK_NULL_HANDLE);
    vkQueueWaitIdle(ctx->queue);

    void *out = malloc(*out_size);
    void *staging_map;
    vkMapMemory(ctx->device, readback_mem, 0, *out_size, 0, &staging_map);
    memcpy(out, staging_map, *out_size);
    vkUnmapMemory(ctx->device, readback_mem);

    /* Cleanup */
    vkDestroyBuffer(ctx->device, staging, NULL);
    vkFreeMemory(ctx->device, readback_mem, NULL);
    vkDestroyBuffer(ctx->device, vbuf, NULL);
    vkFreeMemory(ctx->device, vbuf_mem, NULL);
    vkDestroyCommandPool(ctx->device, pool, NULL);
    vkDestroyPipeline(ctx->device, pipeline[0], NULL);
    vkDestroyPipeline(ctx->device, pipeline[1], NULL);
    vkDestroyShaderModule(ctx->device, vs1, NULL);
    vkDestroyShaderModule(ctx->device, fs1, NULL);
    vkDestroyShaderModule(ctx->device, vs2, NULL);
    vkDestroyShaderModule(ctx->device, fs2, NULL);
    vkDestroyPipelineLayout(ctx->device, layout1, NULL);
    vkDestroyPipelineLayout(ctx->device, layout2, NULL);
    vkDestroyDescriptorPool(ctx->device, dpool, NULL);
    vkDestroyDescriptorSetLayout(ctx->device, dsl, NULL);
    vkDestroyFramebuffer(ctx->device, fb, NULL);
    vkDestroyRenderPass(ctx->device, rp, NULL);
    vkDestroyImageView(ctx->device, color_view, NULL);
    vkDestroyImage(ctx->device, color_img, NULL);
    vkFreeMemory(ctx->device, color_mem, NULL);

    return out;
}
