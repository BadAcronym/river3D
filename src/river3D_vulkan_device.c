#include "river3D_main.h"
#include "river3D_vulkan.h"
#include "rv_print_macros.h"

#include "pd_dyn_arr.h"

#include <inttypes.h>

#include <vulkan/vulkan_core.h>

f_internal bool checkDeviceExtensionSupport
(
    VkPhysicalDevice device
){
    u32 availExtensionCount = 0;

    vkEnumerateDeviceExtensionProperties(device, 0, &availExtensionCount, 0);
    VkExtensionProperties availableExtensions[availExtensionCount];
    vkEnumerateDeviceExtensionProperties(device, 0, &availExtensionCount,
                                         availableExtensions);

    for(u16 i = 0; i < RV_DEVICE_EXTENSION_COUNT; ++i)
    {
        bool       found    = false;
        StringView required = pdCstrSV(rvReqDeviceExtensions[i]);
        for(u16 j = 0; j < availExtensionCount; ++j)
        {
            StringView avail = pdCstrSV(availableExtensions[j].extensionName);
            if(pdSVSame(required, avail))
            {
                found = true;
                break;
            }
        }
        if(!found)
        {
            RV_ERROR("unable to find extension: '"PRI_SV"'.", ARG_SV(required));
            return false;
        }
    }

    return true;
}

QueueFamilyIndices findQueueFamilies
(
    const VkPhysicalDevice device,
    const VkSurfaceKHR     surface
){
    u32 queueFamilyCount = 0;
    QueueFamilyIndices indices = {0};

    // ASAN: SIGABRT here because device is NULL.
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, 0);

    VkQueueFamilyProperties physicalQueueFamilies[queueFamilyCount];
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, physicalQueueFamilies);

    VkBool32 presentSupport = false;

    for(u32 i = 0; i < queueFamilyCount; ++i)
    {
        if(physicalQueueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
        {
            indices.graphicsIndex = i;
        }

        if(physicalQueueFamilies[i].queueFlags & VK_QUEUE_TRANSFER_BIT &&
           i != indices.graphicsIndex
        ){
            indices.transferIndex = i;
        }

        vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);
        if(presentSupport)
        {
            indices.presentIndex = i;
        }

        if(indices.graphicsIndex != U32MAX &&
           indices.transferIndex != U32MAX &&
           indices.presentIndex  != U32MAX
        ){
            break;
        }
    }

    if(indices.transferIndex == U32MAX)
    {
        indices.transferIndex = indices.graphicsIndex;
    }

    return indices;
}

f_internal u32 rateDeviceSuitability
(
    const EngineData       *engine,
    const VkPhysicalDevice device
){
    RV_ASSERT(device, "DEVICE IS NULL");

    u32 score = 0;
    QueueFamilyIndices indices = findQueueFamilies(device, engine->vkData->surface);

    if(indices.graphicsIndex == U32MAX ||
       indices.transferIndex == U32MAX ||
       indices.presentIndex  == U32MAX
    ){
        fprintf(stderr, "TESTING: a queue family index was not found.\n");
        RV_TRACE("a queue family index was not found.");
        return 0;
    }

    VkPhysicalDeviceProperties rateDeviceProperties = {0};
    vkGetPhysicalDeviceProperties(device, &rateDeviceProperties);

    VkPhysicalDeviceFeatures rateDeviceFeatures = {0};
    vkGetPhysicalDeviceFeatures(device, &rateDeviceFeatures);

    if(!rateDeviceFeatures.samplerAnisotropy || !rateDeviceFeatures.geometryShader)
    {
        fprintf(stderr, "TESTING: sampling\n");
        RV_TRACE("device does not support sampling or geometry shaders.");
        return 0;
    }

    if(!checkDeviceExtensionSupport(device))
    {
        fprintf(stderr, "TESTING: ext\n");
        RV_TRACE("device does not support required device extensions.");
        return 0;
    }
    else
    {
        SwapchainSupportDetails swapSupport =
            querySwapchainSupport(device, engine->vkData->surface);
        if(!pdArrSize(swapSupport.formats) || !pdArrSize(swapSupport.presentModes)
        ){
            fprintf(stderr, "TESTING: swap\n");
            RV_TRACE("device does not support swapchain.");
            return 0;
        }
    }

    if(rateDeviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
    {
        score += 1000;
    }
    score += rateDeviceProperties.limits.maxImageDimension1D;
    score += rateDeviceProperties.limits.maxImageDimension2D / 10;
    score += rateDeviceProperties.limits.maxImageDimension3D / 100;

    if(indices.presentIndex == indices.graphicsIndex)
    {
        score += 500;
    }

    if(indices.transferIndex != indices.graphicsIndex)
    {
        score += 250;
    }

    return score;
}

SwapchainSupportDetails querySwapchainSupport
(
    const VkPhysicalDevice physicalDevice,
    const VkSurfaceKHR     surface
){
    u32 formatCount      = 0;
    u32 presentModeCount = 0;

    SwapchainSupportDetails details = {0};

    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface,
                                              &details.capabilities);
    vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount, 0);
    vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface,
                                              &presentModeCount, 0);

    if(0 != formatCount)
    {
        pdArrReserve(details.formats, formatCount);
        vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount,
                                             details.formats);
    }

    if(presentModeCount)
    {
        pdArrReserve(details.presentModes, presentModeCount);
        vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface,
                                                  &presentModeCount,
                                                  details.presentModes);
    }

    return details;
}

void pickPhysicalDevice
(
    EngineData *engine
){
    u32 deviceCount = 0;

    vkEnumeratePhysicalDevices(engine->vkData->instance, &deviceCount, 0);
    if(deviceCount == 0)
    {
        RV_ERROR("failed to find any GPU with vulkan support.");
        return;
    }

    RV_DEBUG("found %"PRIu32" suitable devices.", deviceCount);

    VkPhysicalDevice devices[deviceCount];
    vkEnumeratePhysicalDevices(engine->vkData->instance, &deviceCount, devices);

    SuitabilityCandidate *candidates = 0;
    pdArrReserve(candidates, 2);

    for(u64 i = 0; i < deviceCount; ++i)
    {
        SuitabilityCandidate pair;
        pair.device = devices[i];
        pair.score  = rateDeviceSuitability(engine, devices[i]);

        pdArrPush(candidates, pair);
    }

    u32 maxScore = 0;
    for(u64 i = 0; i < pdArrSize(candidates); ++i)
    {
        if(candidates[i].score > maxScore)
        {
            engine->vkData->physicalDevice = candidates[i].device;
            maxScore = candidates[i].score;
        }
    }

    if(!maxScore)
    {
        RV_ERROR("failed to find a suitable GPU!");
        return;
    }

    pdArrFree(candidates);
}

void createLogicalDevice
(
    EngineData *engine
){
    QueueFamilyIndices indices = findQueueFamilies(engine->vkData->physicalDevice,
                                                   engine->vkData->surface);
    engine->vkData->logicalQueueFamilies.graphicsIndex = indices.graphicsIndex;
    engine->vkData->logicalQueueFamilies.transferIndex = indices.transferIndex;
    engine->vkData->logicalQueueFamilies.presentIndex  = indices.presentIndex;
    engine->vkData->msaaSamples                        = getMaxMSAASamples(engine);

    VkDeviceQueueCreateInfo *queueCreateInfos = 0;

    // LOOKUP: do I need this to be a set? I think so, so I might want to de-duplicate
    // and just push to a vector. then, set size accordingly below.
    // std::set<u32> uniqueQueueFamilies =
    u32 uniqueQueueFamilies[3] =
    {
        engine->vkData->logicalQueueFamilies.graphicsIndex,
        engine->vkData->logicalQueueFamilies.transferIndex,
        engine->vkData->logicalQueueFamilies.presentIndex
    };

    f32 queuePriority = 1.0f;
    for(size i = 0; i < 3; ++i)
    {
        VkDeviceQueueCreateInfo queueCreateInfo = {0};
        queueCreateInfo.sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queueCreateInfo.queueFamilyIndex = uniqueQueueFamilies[i];
        queueCreateInfo.queueCount       = 1;
        queueCreateInfo.pQueuePriorities = &queuePriority;
        pdArrPush(queueCreateInfos, queueCreateInfo);
    }

    VkPhysicalDeviceFeatures deviceFeatures = {0};
    deviceFeatures.samplerAnisotropy = VK_TRUE;

    VkDeviceCreateInfo deviceCI = {0};
    deviceCI.sType                   = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    deviceCI.pQueueCreateInfos       = queueCreateInfos;
    deviceCI.queueCreateInfoCount    = pdArrSize(queueCreateInfos);
    deviceCI.pEnabledFeatures        = &deviceFeatures;
    deviceCI.enabledExtensionCount   = RV_DEVICE_EXTENSION_COUNT;
    deviceCI.ppEnabledExtensionNames = rvReqDeviceExtensions;

    #ifdef DEBUG
        deviceCI.enabledLayerCount   = RV_VALIDATION_LAYER_COUNT;
        deviceCI.ppEnabledLayerNames = rvReqValidationLayers;
    #else
        deviceCI.enabledLayerCount = 0;
    #endif

    VkResult result = vkCreateDevice(engine->vkData->physicalDevice, &deviceCI, 0,
                                     &engine->vkData->logicalDevice);
    RV_ASSERT(result == VK_SUCCESS, "failed to create logical device.");

    vkGetDeviceQueue(engine->vkData->logicalDevice,
                     engine->vkData->logicalQueueFamilies.graphicsIndex, 0,
                     &engine->vkData->graphicsQueue);
    vkGetDeviceQueue(engine->vkData->logicalDevice,
                     engine->vkData->logicalQueueFamilies.transferIndex, 0,
                     &engine->vkData->transferQueue);
    vkGetDeviceQueue(engine->vkData->logicalDevice,
                     engine->vkData->logicalQueueFamilies.presentIndex, 0,
                     &engine->vkData->presentQueue);

    vkGetPhysicalDeviceProperties(engine->vkData->physicalDevice,
                                  &engine->vkData->deviceProperties);
    vkGetPhysicalDeviceFeatures(engine->vkData->physicalDevice, &deviceFeatures);
    vkGetPhysicalDeviceMemoryProperties(engine->vkData->physicalDevice,
                                        &engine->vkData->deviceMemoryProperties);
}

VkSampleCountFlagBits getMaxMSAASamples
(
    const EngineData *engine
){
    VkSampleCountFlags counts =
        engine->vkData->deviceProperties.limits.framebufferColorSampleCounts &
        engine->vkData->deviceProperties.limits.framebufferDepthSampleCounts;

    if(counts & VK_SAMPLE_COUNT_64_BIT) { return VK_SAMPLE_COUNT_64_BIT; }
    if(counts & VK_SAMPLE_COUNT_32_BIT) { return VK_SAMPLE_COUNT_32_BIT; }
    if(counts & VK_SAMPLE_COUNT_16_BIT) { return VK_SAMPLE_COUNT_16_BIT; }
    if(counts & VK_SAMPLE_COUNT_8_BIT)  { return VK_SAMPLE_COUNT_8_BIT;  }
    if(counts & VK_SAMPLE_COUNT_4_BIT)  { return VK_SAMPLE_COUNT_4_BIT;  }
    if(counts & VK_SAMPLE_COUNT_2_BIT)  { return VK_SAMPLE_COUNT_2_BIT;  }

    return VK_SAMPLE_COUNT_1_BIT;
}
