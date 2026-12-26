// Store the Vulkan device, queue and supported features.
#ifndef VK_SETUP_H
#define VK_SETUP_H

#include <vulkan/vulkan.h>

typedef struct {
    VkInstance instance;
    VkPhysicalDevice gpu;
    VkDevice device;
    VkQueue queue;
    uint32_t queue_family;
    int pipeline_exec_props;
    VkPhysicalDeviceFeatures features;
    int barycentric, float16;
    int conservative, underestimation;
    VkPhysicalDeviceFloatControlsProperties fp;
    VkPhysicalDeviceSubgroupProperties subgroup;
    float max_anisotropy;
    VkImage pass_image;
    VkDeviceMemory pass_memory;
    void *pass_pixels;
} VGPUContext;

int vgpu_init(VGPUContext *ctx);

void vgpu_cleanup(VGPUContext *ctx);

int vgpu_find_memory(VGPUContext *ctx, uint32_t type_bits, VkMemoryPropertyFlags flags);

#endif
