#include "vk_setup.h"
#include "util.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int vgpu_find_memory(VGPUContext *ctx, uint32_t type_bits, VkMemoryPropertyFlags flags) {
    VkPhysicalDeviceMemoryProperties props;
    vkGetPhysicalDeviceMemoryProperties(ctx->gpu, &props);
    for (uint32_t i = 0; i < props.memoryTypeCount; i++) {
        if ((type_bits & (1 << i)) && (props.memoryTypes[i].propertyFlags & flags) == flags)
            return i;
    }
    return -1;
}

int vgpu_init(VGPUContext *ctx) {
    memset(ctx, 0, sizeof(*ctx));

    /* Create instance — no extensions needed for headless */
    VkInstanceCreateInfo inst_info = { .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO };
    if (vkCreateInstance(&inst_info, NULL, &ctx->instance) != VK_SUCCESS)
        die("vkCreateInstance failed");

    /* Pick first GPU the loader gives us */
    uint32_t gpu_count = 1;
    vkEnumeratePhysicalDevices(ctx->instance, &gpu_count, &ctx->gpu);
    if (gpu_count == 0) die("no Vulkan GPU found");

    /* Print which GPU we got — useful to verify NVIDIA vs Lavapipe */
    VkPhysicalDeviceProperties gpu_props;
    vkGetPhysicalDeviceProperties(ctx->gpu, &gpu_props);
    printf("GPU: %s\n", gpu_props.deviceName);
    printf("GPU_ID: vendorID=0x%04x deviceID=0x%04x deviceType=%u\n",
           gpu_props.vendorID, gpu_props.deviceID, (unsigned)gpu_props.deviceType);

    /* Find a queue family that supports graphics */
    uint32_t qf_count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(ctx->gpu, &qf_count, NULL);
    VkQueueFamilyProperties qf_props[32];
    vkGetPhysicalDeviceQueueFamilyProperties(ctx->gpu, &qf_count, qf_props);

    ctx->queue_family = UINT32_MAX;
    for (uint32_t i = 0; i < qf_count; i++) {
        if (qf_props[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            ctx->queue_family = i;
            break;
        }
    }
    if (ctx->queue_family == UINT32_MAX) die("no graphics queue");

    /* Create device with one queue + optional extensions */
    float priority = 1.0f;
    VkDeviceQueueCreateInfo queue_info = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .queueFamilyIndex = ctx->queue_family,
        .queueCount = 1,
        .pQueuePriorities = &priority,
    };

    /* Try to enable optional extensions if available */
    const char *ext_names[4];
    uint32_t ext_count = 0;
    int have_bary = 0;
    int have_exec_props = 0;
    uint32_t avail_count = 0;
    vkEnumerateDeviceExtensionProperties(ctx->gpu, NULL, &avail_count, NULL);
    VkExtensionProperties *avail = malloc(avail_count * sizeof(*avail));
    vkEnumerateDeviceExtensionProperties(ctx->gpu, NULL, &avail_count, avail);
    for (uint32_t i = 0; i < avail_count; i++) {
        if (strcmp(avail[i].extensionName, "VK_KHR_fragment_shader_barycentric") == 0) {
            ext_names[ext_count++] = "VK_KHR_fragment_shader_barycentric";
            have_bary = 1;
        }
        if (strcmp(avail[i].extensionName, "VK_KHR_pipeline_executable_properties") == 0) {
            ext_names[ext_count++] = "VK_KHR_pipeline_executable_properties";
            have_exec_props = 1;
        }
    }
    free(avail);

    /* Build the feature pNext chain. Only chain a feature struct for an
     * extension we actually enabled (chaining a feature the driver doesn't
     * recognize would make vkCreateDevice fail on some drivers). */
    void *feat_chain = NULL;

    VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR bary_feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_BARYCENTRIC_FEATURES_KHR,
        .fragmentShaderBarycentric = VK_TRUE,
    };
    if (have_bary) { bary_feat.pNext = feat_chain; feat_chain = &bary_feat; }

    VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR exec_feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_EXECUTABLE_PROPERTIES_FEATURES_KHR,
        .pipelineExecutableInfo = VK_TRUE,
    };
    if (have_exec_props) { exec_feat.pNext = feat_chain; feat_chain = &exec_feat; }

    ctx->pipeline_exec_props = have_exec_props;

    VkDeviceCreateInfo dev_info = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext = feat_chain,
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queue_info,
        .enabledExtensionCount = ext_count,
        .ppEnabledExtensionNames = ext_names,
    };
    if (vkCreateDevice(ctx->gpu, &dev_info, NULL, &ctx->device) != VK_SUCCESS)
        die("vkCreateDevice failed");
    if (have_bary) printf("  Barycentric extension: enabled\n");
    if (have_exec_props) printf("  Pipeline executable properties: enabled\n");

    vkGetDeviceQueue(ctx->device, ctx->queue_family, 0, &ctx->queue);
    return 0;
}

void vgpu_cleanup(VGPUContext *ctx) {
    if (ctx->device) vkDestroyDevice(ctx->device, NULL);
    if (ctx->instance) vkDestroyInstance(ctx->instance, NULL);
}
