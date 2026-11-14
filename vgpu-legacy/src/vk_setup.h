#ifndef VK_SETUP_H
#define VK_SETUP_H

#include <vulkan/vulkan.h>

/* Everything we need to render */
typedef struct {
    VkInstance instance;
    VkPhysicalDevice gpu;
    VkDevice device;
    VkQueue queue;
    uint32_t queue_family;
    int pipeline_exec_props;  /* 1 if VK_KHR_pipeline_executable_properties enabled */
} VGPUContext;

/* Create instance + pick GPU + create device.
   Returns 0 on success. */
int vgpu_init(VGPUContext *ctx);

/* Clean up everything */
void vgpu_cleanup(VGPUContext *ctx);

/* Find a memory type index matching flags. Returns -1 if not found. */
int vgpu_find_memory(VGPUContext *ctx, uint32_t type_bits, VkMemoryPropertyFlags flags);

#endif
