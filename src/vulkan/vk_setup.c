// Select a Vulkan device and enable supported probe features.
#include "vk_setup.h"
#include "record.h"
#include "util.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int vgpu_find_memory(VGPUContext *ctx, uint32_t type_bits, VkMemoryPropertyFlags flags) {
    VkPhysicalDeviceMemoryProperties props;
    vkGetPhysicalDeviceMemoryProperties(ctx->gpu, &props);
    for (uint32_t i = 0; i < props.memoryTypeCount; i++) {
        if ((type_bits & (1u << i)) && (props.memoryTypes[i].propertyFlags & flags) == flags)
            return i;
    }
    return -1;
}

int vgpu_init(VGPUContext *ctx) {
    memset(ctx, 0, sizeof(*ctx));

    VkApplicationInfo app = { .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO, .apiVersion = VK_API_VERSION_1_2 };
    VkInstanceCreateInfo inst_info = { .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, .pApplicationInfo = &app };
    if (vkCreateInstance(&inst_info, NULL, &ctx->instance) != VK_SUCCESS)
        die("vkCreateInstance failed");

    uint32_t gpu_count = 0;
    if (vkEnumeratePhysicalDevices(ctx->instance, &gpu_count, NULL) != VK_SUCCESS || !gpu_count)
        die("no Vulkan devices");
    VkPhysicalDevice devices[gpu_count];
    if (vkEnumeratePhysicalDevices(ctx->instance, &gpu_count, devices) != VK_SUCCESS)
        die("cannot enumerate Vulkan devices");
    for (uint32_t i=0; i<gpu_count; i++) {
        VkPhysicalDevicePCIBusInfoPropertiesEXT bus = {
            .sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PCI_BUS_INFO_PROPERTIES_EXT, .pciBus=UINT32_MAX,
        };
        VkPhysicalDeviceDriverProperties driver = {
            .sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES, .pNext=&bus,
        };
        VkPhysicalDeviceProperties2 info = {
            .sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext=&driver,
        };
        vkGetPhysicalDeviceProperties2(devices[i],&info);
        const VkPhysicalDeviceProperties *p=&info.properties;
        if (p->apiVersion<VK_API_VERSION_1_2 || bus.pciBus>255 ||
            (p->deviceType!=VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU && p->deviceType!=VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)) continue;
        char pci[48],ver[512];
        snprintf(pci,sizeof(pci),"%04x:%02x:%02x.%x",bus.pciDomain,bus.pciBus,bus.pciDevice,bus.pciFunction);
        snprintf(ver,sizeof(ver),"%.200s %.200s %u",driver.driverName,driver.driverInfo,p->driverVersion);
        if (physical_gpu(p->deviceName,ver,pci,p->vendorID,p->deviceID)) {
            ctx->gpu=devices[i];
            break;
        }
    }
    if (!ctx->gpu) die("no matching physical Vulkan GPU with a Linux PCI address");

    uint32_t qf_count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(ctx->gpu, &qf_count, NULL);
    VkQueueFamilyProperties qf_props[qf_count];
    vkGetPhysicalDeviceQueueFamilyProperties(ctx->gpu, &qf_count, qf_props);

    ctx->queue_family = UINT32_MAX;
    for (uint32_t i = 0; i < qf_count; i++) {
        if (qf_props[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            ctx->queue_family = i;
            break;
        }
    }
    if (ctx->queue_family == UINT32_MAX) die("no graphics queue");

    float priority = 1.0f;
    VkDeviceQueueCreateInfo queue_info = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .queueFamilyIndex = ctx->queue_family,
        .queueCount = 1,
        .pQueuePriorities = &priority,
    };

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
        if (!strcmp(avail[i].extensionName,VK_EXT_CONSERVATIVE_RASTERIZATION_EXTENSION_NAME)) {
            ctx->conservative=1;
            ext_names[ext_count++]=VK_EXT_CONSERVATIVE_RASTERIZATION_EXTENSION_NAME;
        }
    }
    free(avail);
    VkPhysicalDeviceConservativeRasterizationPropertiesEXT conservative={
        .sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CONSERVATIVE_RASTERIZATION_PROPERTIES_EXT,
    };
    ctx->fp.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FLOAT_CONTROLS_PROPERTIES;
    ctx->subgroup.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_PROPERTIES;
    ctx->fp.pNext=&ctx->subgroup;
    if (ctx->conservative) ctx->subgroup.pNext=&conservative;
    VkPhysicalDeviceProperties2 props={.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext=&ctx->fp};
    vkGetPhysicalDeviceProperties2(ctx->gpu,&props);
    ctx->subgroup.pNext=NULL;
    ctx->underestimation=conservative.primitiveUnderestimation;
    ctx->max_anisotropy=props.properties.limits.maxSamplerAnisotropy;

    VkPhysicalDeviceShaderFloat16Int8Features half = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT16_INT8_FEATURES,
    };
    void *feat_chain = &half;

    VkPhysicalDeviceFragmentShaderBarycentricFeaturesKHR bary_feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_BARYCENTRIC_FEATURES_KHR,
    };
    if (have_bary) { bary_feat.pNext = feat_chain; feat_chain = &bary_feat; }

    VkPhysicalDevicePipelineExecutablePropertiesFeaturesKHR exec_feat = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PIPELINE_EXECUTABLE_PROPERTIES_FEATURES_KHR,
    };
    if (have_exec_props) { exec_feat.pNext = feat_chain; feat_chain = &exec_feat; }

    VkPhysicalDeviceFeatures2 supported = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, .pNext = feat_chain,
    };
    vkGetPhysicalDeviceFeatures2(ctx->gpu, &supported);
    ctx->features = (VkPhysicalDeviceFeatures){
        .wideLines = supported.features.wideLines,
        .fillModeNonSolid = supported.features.fillModeNonSolid,
        .logicOp = supported.features.logicOp,
        .sampleRateShading = supported.features.sampleRateShading,
        .samplerAnisotropy = supported.features.samplerAnisotropy,
        .tessellationShader = supported.features.tessellationShader,
        .textureCompressionBC=supported.features.textureCompressionBC,
        .shaderClipDistance=supported.features.shaderClipDistance,
        .shaderFloat64=supported.features.shaderFloat64,
        .shaderInt16=supported.features.shaderInt16,
        .shaderInt64=supported.features.shaderInt64,
    };
    ctx->float16 = half.shaderFloat16;
    ctx->barycentric = bary_feat.fragmentShaderBarycentric;
    ctx->pipeline_exec_props = exec_feat.pipelineExecutableInfo;

    VkDeviceCreateInfo dev_info = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext = feat_chain,
        .pEnabledFeatures = &ctx->features,
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queue_info,
        .enabledExtensionCount = ext_count,
        .ppEnabledExtensionNames = ext_names,
    };
    if (vkCreateDevice(ctx->gpu, &dev_info, NULL, &ctx->device) != VK_SUCCESS)
        die("vkCreateDevice failed");

    vkGetDeviceQueue(ctx->device, ctx->queue_family, 0, &ctx->queue);
    return 0;
}

void vgpu_cleanup(VGPUContext *ctx) {
    if (ctx->device) vkDestroyDevice(ctx->device, NULL);
    if (ctx->instance) vkDestroyInstance(ctx->instance, NULL);
}
