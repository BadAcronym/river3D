#include "river3D_main.h"
#include "river3D_vulkan.h"
#include "rv_print_macros.h"

#include "pd_dyn_arr.h"
#include "pd_int_types.h"
#include "pd_string_view.h"

#ifdef DEBUG

s_global VkResult codes[61] =
{
    VK_SUCCESS,
    VK_NOT_READY,
    VK_TIMEOUT,
    VK_EVENT_SET,
    VK_EVENT_RESET,
    VK_INCOMPLETE,
    VK_ERROR_OUT_OF_HOST_MEMORY,
    VK_ERROR_OUT_OF_DEVICE_MEMORY,
    VK_ERROR_INITIALIZATION_FAILED,
    VK_ERROR_DEVICE_LOST,
    VK_ERROR_MEMORY_MAP_FAILED,
    VK_ERROR_LAYER_NOT_PRESENT,
    VK_ERROR_EXTENSION_NOT_PRESENT,
    VK_ERROR_FEATURE_NOT_PRESENT,
    VK_ERROR_INCOMPATIBLE_DRIVER,
    VK_ERROR_TOO_MANY_OBJECTS,
    VK_ERROR_FORMAT_NOT_SUPPORTED,
    VK_ERROR_FRAGMENTED_POOL,
    VK_ERROR_UNKNOWN,
    VK_ERROR_VALIDATION_FAILED,
    VK_ERROR_OUT_OF_POOL_MEMORY,
    VK_ERROR_INVALID_EXTERNAL_HANDLE,
    VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS,
    VK_ERROR_FRAGMENTATION,
    VK_PIPELINE_COMPILE_REQUIRED,
    VK_ERROR_NOT_PERMITTED,
    VK_ERROR_SURFACE_LOST_KHR,
    VK_ERROR_NATIVE_WINDOW_IN_USE_KHR,
    VK_SUBOPTIMAL_KHR,
    VK_ERROR_OUT_OF_DATE_KHR,
    VK_ERROR_INCOMPATIBLE_DISPLAY_KHR,
    VK_ERROR_INVALID_SHADER_NV,
    VK_ERROR_IMAGE_USAGE_NOT_SUPPORTED_KHR,
    VK_ERROR_VIDEO_PICTURE_LAYOUT_NOT_SUPPORTED_KHR,
    VK_ERROR_VIDEO_PROFILE_OPERATION_NOT_SUPPORTED_KHR,
    VK_ERROR_VIDEO_PROFILE_FORMAT_NOT_SUPPORTED_KHR,
    VK_ERROR_VIDEO_PROFILE_CODEC_NOT_SUPPORTED_KHR,
    VK_ERROR_VIDEO_STD_VERSION_NOT_SUPPORTED_KHR,
    VK_ERROR_INVALID_DRM_FORMAT_MODIFIER_PLANE_LAYOUT_EXT,
    VK_ERROR_PRESENT_TIMING_QUEUE_FULL_EXT,
    VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT,
    VK_THREAD_IDLE_KHR,
    VK_THREAD_DONE_KHR,
    VK_OPERATION_DEFERRED_KHR,
    VK_OPERATION_NOT_DEFERRED_KHR,
    VK_ERROR_INVALID_VIDEO_STD_PARAMETERS_KHR,
    VK_ERROR_COMPRESSION_EXHAUSTED_EXT,
    VK_INCOMPATIBLE_SHADER_BINARY_EXT,
    VK_PIPELINE_BINARY_MISSING_KHR,
    VK_ERROR_NOT_ENOUGH_SPACE_KHR,
    VK_ERROR_VALIDATION_FAILED_EXT,
    VK_ERROR_OUT_OF_POOL_MEMORY_KHR,
    VK_ERROR_INVALID_EXTERNAL_HANDLE_KHR,
    VK_ERROR_FRAGMENTATION_EXT,
    VK_ERROR_NOT_PERMITTED_EXT,
    VK_ERROR_NOT_PERMITTED_KHR,
    VK_ERROR_INVALID_DEVICE_ADDRESS_EXT,
    VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS_KHR,
    VK_PIPELINE_COMPILE_REQUIRED_EXT,
    VK_ERROR_PIPELINE_COMPILE_REQUIRED_EXT,
    VK_ERROR_INCOMPATIBLE_SHADER_BINARY_EXT // is a legacy alias
};

s_global StringView codeStrings[62] =
{
    { .data = "VK_SUCCESS",                                            .size = 10 },
    { .data = "VK_NOT_READY",                                          .size = 12 },
    { .data = "VK_TIMEOUT",                                            .size = 10 },
    { .data = "VK_EVENT_SET",                                          .size = 12 },
    { .data = "VK_EVENT_RESET",                                        .size = 14 },
    { .data = "VK_INCOMPLETE",                                         .size = 13 },
    { .data = "VK_ERROR_OUT_OF_HOST_MEMORY",                           .size = 27 },
    { .data = "VK_ERROR_OUT_OF_DEVICE_MEMORY",                         .size = 29 },
    { .data = "VK_ERROR_INITIALIZATION_FAILED",                        .size = 30 },
    { .data = "VK_ERROR_DEVICE_LOST",                                  .size = 20 },
    { .data = "VK_ERROR_MEMORY_MAP_FAILED",                            .size = 26 },
    { .data = "VK_ERROR_LAYER_NOT_PRESENT",                            .size = 26 },
    { .data = "VK_ERROR_EXTENSION_NOT_PRESENT",                        .size = 30 },
    { .data = "VK_ERROR_FEATURE_NOT_PRESENT",                          .size = 28 },
    { .data = "VK_ERROR_INCOMPATIBLE_DRIVER",                          .size = 28 },
    { .data = "VK_ERROR_TOO_MANY_OBJECTS",                             .size = 25 },
    { .data = "VK_ERROR_FORMAT_NOT_SUPPORTED",                         .size = 29 },
    { .data = "VK_ERROR_FRAGMENTED_POOL",                              .size = 24 },
    { .data = "VK_ERROR_UNKNOWN",                                      .size = 16 },
    { .data = "VK_ERROR_VALIDATION_FAILED",                            .size = 26 },
    { .data = "VK_ERROR_OUT_OF_POOL_MEMORY",                           .size = 27 },
    { .data = "VK_ERROR_INVALID_EXTERNAL_HANDLE",                      .size = 32 },
    { .data = "VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS",               .size = 39 },
    { .data = "VK_ERROR_FRAGMENTATION",                                .size = 22 },
    { .data = "VK_PIPELINE_COMPILE_REQUIRED",                          .size = 28 },
    { .data = "VK_ERROR_NOT_PERMITTED",                                .size = 22 },
    { .data = "VK_ERROR_SURFACE_LOST_KHR",                             .size = 25 },
    { .data = "VK_ERROR_NATIVE_WINDOW_IN_USE_KHR",                     .size = 34 },
    { .data = "VK_SUBOPTIMAL_KHR",                                     .size = 17 },
    { .data = "VK_ERROR_OUT_OF_DATE_KHR",                              .size = 24 },
    { .data = "VK_ERROR_INCOMPATIBLE_DISPLAY_KHR",                     .size = 34 },
    { .data = "VK_ERROR_INVALID_SHADER_NV",                            .size = 26 },
    { .data = "VK_ERROR_IMAGE_USAGE_NOT_SUPPORTED_KHR",                .size = 38 },
    { .data = "VK_ERROR_VIDEO_PICTURE_LAYOUT_NOT_SUPPORTED_KHR",       .size = 47 },
    { .data = "VK_ERROR_VIDEO_PROFILE_OPERATION_NOT_SUPPORTED_KHR",    .size = 50 },
    { .data = "VK_ERROR_VIDEO_PROFILE_FORMAT_NOT_SUPPORTED_KHR",       .size = 47 },
    { .data = "VK_ERROR_VIDEO_PROFILE_CODEC_NOT_SUPPORTED_KHR",        .size = 46 },
    { .data = "VK_ERROR_VIDEO_STD_VERSION_NOT_SUPPORTED_KHR",          .size = 44 },
    { .data = "VK_ERROR_INVALID_DRM_FORMAT_MODIFIER_PLANE_LAYOUT_EXT", .size = 53 },
    { .data = "VK_ERROR_PRESENT_TIMING_QUEUE_FULL_EXT",                .size = 38 },
    { .data = "VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT",          .size = 44 },
    { .data = "VK_THREAD_IDLE_KHR",                                    .size = 18 },
    { .data = "VK_THREAD_DONE_KHR",                                    .size = 18 },
    { .data = "VK_OPERATION_DEFERRED_KHR",                             .size = 25 },
    { .data = "VK_OPERATION_NOT_DEFERRED_KHR",                         .size = 29 },
    { .data = "VK_ERROR_INVALID_VIDEO_STD_PARAMETERS_KHR",             .size = 41 },
    { .data = "VK_ERROR_COMPRESSION_EXHAUSTED_EXT",                    .size = 34 },
    { .data = "VK_INCOMPATIBLE_SHADER_BINARY_EXT",                     .size = 33 },
    { .data = "VK_PIPELINE_BINARY_MISSING_KHR",                        .size = 30 },
    { .data = "VK_ERROR_NOT_ENOUGH_SPACE_KHR",                         .size = 29 },
    { .data = "VK_ERROR_VALIDATION_FAILED_EXT",                        .size = 30 },
    { .data = "VK_ERROR_OUT_OF_POOL_MEMORY_KHR",                       .size = 31 },
    { .data = "VK_ERROR_INVALID_EXTERNAL_HANDLE_KHR",                  .size = 36 },
    { .data = "VK_ERROR_FRAGMENTATION_EXT",                            .size = 26 },
    { .data = "VK_ERROR_NOT_PERMITTED_EXT",                            .size = 26 },
    { .data = "VK_ERROR_NOT_PERMITTED_KHR",                            .size = 26 },
    { .data = "VK_ERROR_INVALID_DEVICE_ADDRESS_EXT",                   .size = 35 },
    { .data = "VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS_KHR",           .size = 43 },
    { .data = "VK_PIPELINE_COMPILE_REQUIRED_EXT",                      .size = 32 },
    { .data = "VK_ERROR_PIPELINE_COMPILE_REQUIRED_EXT",                .size = 38 },
    { .data = "VK_ERROR_INCOMPATIBLE_SHADER_BINARY_EXT",               .size = 39 },
    { .data = "RV_VK_ERROR_UNKNOWN",                                   .size = 19 }
};

StringView rvTranslateVkResult
(
    const VkResult code
){
    for(u08 i = 0; i < 61; ++i)
    {
        if(code == codes[i])
        {
            return codeStrings[i];
        }
    }

    return codeStrings[61];
}

f_internal VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback
(
    VkDebugUtilsMessageSeverityFlagBitsEXT      messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT             messageType,
    const VkDebugUtilsMessengerCallbackDataEXT  *callbackData,
    void                                        *userData
){
    //can I know which layer is outputting the msg?
    RV_DEBUG("VL says: %s with messageType 0x%X.",
             callbackData->pMessage, messageType);

    return VK_FALSE;
}

f_internal VkResult CreateDebugUtilsMessengerEXT
(
    const EngineData                         *engine,
    const VkDebugUtilsMessengerCreateInfoEXT *createInfo,
    const VkAllocationCallbacks              *allocator
){
    vkCreateMsgr func = (vkCreateMsgr)
                        vkGetInstanceProcAddr(engine->vkData->instance,
                                              "vkCreateDebugUtilsMessengerEXT");
    if(func)
    {
        return func(engine->vkData->instance, createInfo, allocator,
                    &engine->vkData->debugMessenger);
    }
    else
    {
        return VK_ERROR_EXTENSION_NOT_PRESENT;
    }
}

f_internal void DestroyDebugUtilsMessengerEXT
(
    const EngineData            *engine,
    const VkAllocationCallbacks *allocator
){
    vkDestroyMsgr func = (vkDestroyMsgr)
                         vkGetInstanceProcAddr(engine->vkData->instance,
                                               "vkDestroyDebugUtilsMessengerEXT");
    if(func)
    {
        func(engine->vkData->instance, engine->vkData->debugMessenger, allocator);
    }
}

f_internal bool checkValidationLayerSupport
(
    void
){
    u32 availLayerCount = 0;
    vkEnumerateInstanceLayerProperties(&availLayerCount, 0);

    VkLayerProperties layers[availLayerCount];
    vkEnumerateInstanceLayerProperties(&availLayerCount, layers);

    for(u16 i = 0; i < VALIDATION_LAYER_COUNT; ++i)
    {
        StringView required = pdCstrSV(validationLayers[i]);

        for(u16 j = 0; j < availLayerCount; ++j)
        {
            StringView avail = pdCstrSV(layers[j].layerName);
            if(pdSVSame(required, avail))
            {
                goto found;
            }
        }
        RV_ERROR("unable to find validation layer: '"PRI_SV"'.", ARG_SV(required));
        return false;

    found:
        continue;
    }

    return true;
}

f_internal void populateDebugMessengerCreateInfo
(
    VkDebugUtilsMessengerCreateInfoEXT *info
){
    VkDebugUtilsMessengerCreateInfoEXT nullInfo = {0};

    *info                 = nullInfo;
    info->sType           = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    info->sType           = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    info->messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
                            VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                            VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    info->messageType     = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT     |
                            VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT  |
                            VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
    info->pfnUserCallback = debugCallback;
}

void rvSetupDebugMessenger
(
    EngineData *engine
){
    VkDebugUtilsMessengerCreateInfoEXT createInfo = {0};
    populateDebugMessengerCreateInfo(&createInfo);

    VkResult result = CreateDebugUtilsMessengerEXT(engine, &createInfo, 0);
    RV_ASSERT(result == VK_SUCCESS, "failed to set up debug messenger.");
}

#endif

void vkInit
(
    EngineData *engine
){
    rvCreateInstance(engine);

    #ifdef DEBUG
        rvSetupDebugMessenger(engine);
    #endif

    createSurface(engine);
    pickPhysicalDevice(engine);
    createLogicalDevice(engine);

    createSwapchain(engine);

    createRenderPass(engine);
    createDescriptorSetLayout(engine);
    createGraphicsPipeline(engine);

    createCommandPools(engine);
    createDepthResources(engine);
    createFramebuffers(engine);

    createTextureImage(engine, engine->config.projectTexturePath);
    createTextureSampler(engine);

    loadModel(engine, engine->config.projectModelPath);
    createVertexBuffer(engine);
    createUniformBuffers(engine);

    createDescriptorPool(engine);
    createDescriptorSets(engine);

    createCommandBuffers(engine);
    createSyncObjects(engine);

    engine->running = true;
}

void vkShutdown
(
    EngineData *engine
){
    vkDeviceWaitIdle(engine->vkData->logicalDevice);

    cleanupSyncObjects(engine);
    cleanupSwapchain(engine);

    vkDestroySampler(engine->vkData->logicalDevice, engine->vkData->textureSampler, 0);

    vkDestroyImage(engine->vkData->logicalDevice, engine->vkData->textureImage, 0);
    vkFreeMemory(engine->vkData->logicalDevice, engine->vkData->textureImageMemory, 0);
    vkDestroyImageView(engine->vkData->logicalDevice,
                       engine->vkData->textureImageView, 0);

    vkDestroyBuffer(engine->vkData->logicalDevice, engine->vkData->vertexBuffer, 0);
    vkFreeMemory(engine->vkData->logicalDevice, engine->vkData->vertexBufferMemory, 0);

    vkDestroyDescriptorPool(engine->vkData->logicalDevice,
                            engine->vkData->descriptorPool, 0);
    vkDestroyDescriptorSetLayout(engine->vkData->logicalDevice,
                                 engine->vkData->descriptorSetLayout, 0);

    vkDestroyPipeline(engine->vkData->logicalDevice,
                      engine->vkData->graphicsPipeline, 0);
    vkDestroyPipelineLayout(engine->vkData->logicalDevice,
                            engine->vkData->graphicsPipelineLayout, 0);

    vkDestroyRenderPass(engine->vkData->logicalDevice, engine->vkData->renderPass, 0);

    for(size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
    {
        vkDestroyBuffer(engine->vkData->logicalDevice,
                        engine->vkData->uniformBuffers[i], 0);
        vkFreeMemory(engine->vkData->logicalDevice,
                     engine->vkData->uniformBuffersMemory[i], 0);
    }

    vkDestroyCommandPool(engine->vkData->logicalDevice,
                         engine->vkData->graphicsCommandPool, 0);
    vkDestroyCommandPool(engine->vkData->logicalDevice,
                         engine->vkData->transferCommandPool, 0);
    vkDestroyDevice(engine->vkData->logicalDevice, 0);

    #ifdef DEBUG
        DestroyDebugUtilsMessengerEXT(engine, 0);
    #endif

    vkDestroySurfaceKHR(engine->vkData->instance, engine->vkData->surface, 0);
    vkDestroyInstance(engine->vkData->instance, 0);
}

void drawFrame
(
    EngineData *engine
){
    vkWaitForFences(engine->vkData->logicalDevice, 1,
                    &engine->vkData->inFlightFences[engine->vkData->currentFrame],
                    VK_TRUE, U64MAX);

    u32 imageIndex = 0;
    VkResult result = vkAcquireNextImageKHR(engine->vkData->logicalDevice,
                                            engine->vkData->swapchain, U64MAX,
                                            engine->vkData->acquireSemaphore,
                                            VK_NULL_HANDLE, &imageIndex);

    if(result == VK_ERROR_OUT_OF_DATE_KHR)
    {
        recreateSwapchain(engine);
        return;
    }
    else if(result != VK_SUBOPTIMAL_KHR)
    {
        RV_ASSERT(result == VK_SUCCESS, "failed to acquire swapchain image!");
    }

    vkResetFences(engine->vkData->logicalDevice, 1,
                  &engine->vkData->inFlightFences[engine->vkData->currentFrame]);

    updateUniformBuffer(engine, engine->vkData->currentFrame);

    vkResetCommandBuffer(engine->vkData->commandBuffers[engine->vkData->currentFrame], 0);
    recordCommandBuffer(engine, engine->vkData->commandBuffers[engine->vkData->currentFrame],
                        imageIndex);

    VkSemaphore waitSemaphores[1] =
    {
        engine->vkData->acquireSemaphore
    };

    VkSemaphore signalSemaphores[1] =
    {
        engine->vkData->iRPSemaphores[imageIndex]
    };

    VkPipelineStageFlags waitStages[2] =
    {
        VK_PIPELINE_STAGE_VERTEX_INPUT_BIT,
        VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT
    };

    VkSubmitInfo drawSubmitInfo = {0};
    drawSubmitInfo.sType                = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    drawSubmitInfo.waitSemaphoreCount   = sizeof waitSemaphores;
    drawSubmitInfo.pWaitSemaphores      = waitSemaphores;
    drawSubmitInfo.signalSemaphoreCount = sizeof signalSemaphores;
    drawSubmitInfo.pSignalSemaphores    = signalSemaphores;
    drawSubmitInfo.pWaitDstStageMask    = waitStages;
    drawSubmitInfo.commandBufferCount   = 1;
    drawSubmitInfo.pCommandBuffers      = &engine->vkData->commandBuffers[engine->vkData->currentFrame];

    VkResult res = vkQueueSubmit(engine->vkData->graphicsQueue, 1, &drawSubmitInfo,
                                 engine->vkData->inFlightFences[engine->vkData->currentFrame]);

    RV_ASSERT(res == VK_SUCCESS, "failed to submit draw command buffer!");

    VkSwapchainKHR swapchains[1] =
    {
        engine->vkData->swapchain
    };

    VkPresentInfoKHR presentInfo = {0};
    presentInfo.sType              = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    presentInfo.waitSemaphoreCount = 1;
    presentInfo.pWaitSemaphores    = &engine->vkData->iRPSemaphores[imageIndex];
    presentInfo.swapchainCount     = sizeof swapchains;
    presentInfo.pSwapchains        = swapchains;
    presentInfo.pImageIndices      = &imageIndex;
    presentInfo.pResults           = 0;

    VkSemaphore tmp = engine->vkData->iRWSemaphores[imageIndex];
    engine->vkData->iRWSemaphores[imageIndex] = engine->vkData->acquireSemaphore;
    engine->vkData->acquireSemaphore = tmp;

    res = vkQueuePresentKHR(engine->vkData->presentQueue, &presentInfo);

    if(res == VK_ERROR_OUT_OF_DATE_KHR || res == VK_SUBOPTIMAL_KHR ||
       engine->pendingResize
    ){
        engine->pendingResize = false;
        recreateSwapchain(engine);
    }
    else
    {
        RV_ASSERT(res == VK_SUCCESS, "failed to present swapchain image!");
    }

    engine->vkData->currentFrame = (++engine->vkData->currentFrame) %
                                   MAX_FRAMES_IN_FLIGHT;
}

f_internal bool checkInstanceExtensions
(
    const char            **requiredExt,
    u32                   numRequired,
    VkExtensionProperties *instanceExt,
    u32                   numInstance
){
    RV_DEBUG("Present:");
    for(u64 i = 0; i < numInstance; ++i)
    {
        RV_DEBUG("%s", instanceExt[i].extensionName);
    }

    RV_DEBUG("\nRequired:");
    for(u64 i = 0; i < numRequired; ++i)
    {
        bool       extFound = false;
        StringView required = pdCstrSV(requiredExt[i]);
        for(u64 j = 0; j < numInstance; ++j)
        {
            StringView avail = pdCstrSV(instanceExt[i].extensionName);
            if(pdSVSame(required, avail))
            {
                RV_DEBUG("found:\t"PRI_SV, ARG_SV(required));
                extFound = true;
                break;
            }
        }
        if(!extFound)
        {
            RV_ERROR("not found: '"PRI_SV"'", ARG_SV(required));
            return false;
        }
    }

    return true;
}

void rvCreateInstance
(
    EngineData *engine
){
    #ifdef DEBUG
    if(!checkValidationLayerSupport())
    {
        RV_ERROR("validation layers requested, but not available!");
    }
    #endif

    VkApplicationInfo appInfo  = {0};
    appInfo.sType              = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName   = engine->windowName;
    appInfo.applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0);
    appInfo.pEngineName        = "river3D";
    appInfo.engineVersion      = VK_MAKE_API_VERSION(0, 1, 0, 0);
    appInfo.apiVersion         = VK_API_VERSION_1_0;

    u32 instanceExtensionCount = 0;
    vkEnumerateInstanceExtensionProperties(0, &instanceExtensionCount, 0);
    VkExtensionProperties instanceExtensions[instanceExtensionCount];
    vkEnumerateInstanceExtensionProperties(0, &instanceExtensionCount,
                                           instanceExtensions);

    if(!checkInstanceExtensions(rvReqInstanceExtensions,
                                sizeof rvReqInstanceExtensions, instanceExtensions,
                                instanceExtensionCount)
    ){
        RV_ERROR("extensions required, but not available!");
    }

    VkInstanceCreateInfo instanceCI = {0};
    instanceCI.sType                   = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instanceCI.pApplicationInfo        = &appInfo;
    instanceCI.enabledExtensionCount   = sizeof rvReqInstanceExtensions;
    instanceCI.ppEnabledExtensionNames = rvReqInstanceExtensions;
    instanceCI.enabledLayerCount       = 0;

    #ifdef DEBUG
        VkDebugUtilsMessengerCreateInfoEXT debugCI = {0};
        instanceCI.enabledLayerCount   = VALIDATION_LAYER_COUNT;
        instanceCI.ppEnabledLayerNames = validationLayers;

        populateDebugMessengerCreateInfo(&debugCI);
        instanceCI.pNext = (VkDebugUtilsMessengerCreateInfoEXT*)&debugCI;
    #else
        instanceCI.enabledLayerCount = 0;
        instanceCI.pNext             = 0;
    #endif

    if(vkCreateInstance(&instanceCI, 0, &engine->vkData->instance) != VK_SUCCESS)
    {
        RV_ERROR("failed to create instance.");
        return;
    }

    RV_TRACE("Successfully created instance.");
}

void rvDestroyDebugUtilsMessengerEXT
(
    VkInstance                  instance,
    VkDebugUtilsMessengerEXT    messenger,
    const VkAllocationCallbacks *pAllocator
){
    vkDestroyMsgr func = (vkDestroyMsgr)
        vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT");
    if(func)
    {
        func(instance, messenger, pAllocator);
    }
}

void rvCreateSurface
(
    EngineData *engine
){
    // TODO: create surface
    // if(createWindowSurface(engine->vkData->instance, engine->window, 0,
    //                        &engine->vkData->surface) != VK_SUCCESS
    // ){
    //     RV_ERROR("failed to create window surface!");
    // }
    // else
    // {
    //     RV_DEBUG("Successfully created window surface.");
    // }
}

void rvCreateFramebuffers
(
    EngineData *engine
){
    pdArrReserve(engine->vkData->swapchainFramebuffers,
                 pdArrSize(engine->vkData->swapchainImageViews));

    for(u64 i = 0; i < pdArrSize(engine->vkData->swapchainImageViews); ++i)
    {
        VkImageView attachments[] = { engine->vkData->swapchainImageViews[i] };

        VkFramebufferCreateInfo framebufferInfo = {0};
        framebufferInfo.sType           = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        framebufferInfo.renderPass      = engine->vkData->renderPass;
        framebufferInfo.attachmentCount = 1;
        framebufferInfo.pAttachments    = attachments;
        framebufferInfo.width           = engine->vkData->swapchainExtent.width;
        framebufferInfo.height          = engine->vkData->swapchainExtent.height;
        framebufferInfo.layers          = 1;

        if(vkCreateFramebuffer(engine->vkData->logicalDevice, &framebufferInfo, 0,
                               &engine->vkData->swapchainFramebuffers[i]) != VK_SUCCESS
        ){
            RV_ERROR("failed to create framebuffer!");
        }
        else
        {
            RV_DEBUG("Successfully created framebuffer.");
        }
    }
}

void rvCreateCommandPool
(
    EngineData *engine
){
    QueueFamilyIndices queueFamilyIndices =
        findQueueFamilies(engine->vkData->physicalDevice, engine->vkData->surface);

    VkCommandPoolCreateInfo poolInfo = {0};
    poolInfo.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    poolInfo.flags            = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    // TESTING: unsure if this is correct
    // poolInfo.queueFamilyIndex = queueFamilyIndices.graphicsFamily.value();
    poolInfo.queueFamilyIndex = queueFamilyIndices.graphicsIndex;

    // TESTING: unsure
    // if((vkCreateCommandPool(engine->vkData->logicalDevice, &poolInfo, 0,
    //                         &pipeline::commandPool)) != VK_SUCCESS)
    if((vkCreateCommandPool(engine->vkData->logicalDevice, &poolInfo, 0,
                            &engine->vkData->graphicsCommandPool)) != VK_SUCCESS)
    {
        RV_ERROR("failed to create command pool!");
    }
    else
    {
        RV_DEBUG("Successfully created command pool.");
    }
}

void rvCreateCommandBuffer
(
    EngineData *engine
){
    VkCommandBufferAllocateInfo allocInfo = {0};
    allocInfo.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandPool        = engine->vkData->commandPool;
    allocInfo.level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = 1;

    if(vkAllocateCommandBuffers(engine->vkData->logicalDevice, &allocInfo,
                                &engine->vkData->commandBuffer) != VK_SUCCESS)
    {
        RV_ERROR("failed to allocate command buffers!");
    }
    else
    {
        RV_DEBUG("Successfully allocated command buffer.");
    }
}

void rvRecordCommandBuffer
(
    EngineData      *engine,
    VkCommandBuffer commandBuffer,
    u32             imageIndex
){
    VkCommandBufferBeginInfo beginInfo = {0};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    if((vkBeginCommandBuffer(commandBuffer, &beginInfo)) != VK_SUCCESS)
    {
        RV_ERROR("failed to begin recording command buffer!");
    }

    VkClearValue clearColor = {{{0.0f, 0.0f, 0.0f, 1.0f}}};

    VkRenderPassBeginInfo renderPassInfo = {0};
    renderPassInfo.sType             = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    renderPassInfo.renderPass        = engine->vkData->renderPass;
    renderPassInfo.framebuffer       = engine->vkData->swapchainFramebuffers[imageIndex];
    // renderPassInfo.renderArea.offset = {0, 0};
    renderPassInfo.renderArea.extent = engine->vkData->swapchainExtent;
    renderPassInfo.clearValueCount   = 1;
    renderPassInfo.pClearValues      = &clearColor;

    vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
    vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                      engine->vkData->graphicsPipeline);

    VkViewport viewport = {0};
    viewport.x        = 0.0f;
    viewport.y        = 0.0f;
    viewport.width    = (f32)(engine->vkData->swapchainExtent.width);
    viewport.height   = (f32)(engine->vkData->swapchainExtent.height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;

    vkCmdSetViewport(commandBuffer, 0, 1, &viewport);

    VkRect2D scissor = {0};
    // scissor.offset = {0, 0};
    scissor.extent = engine->vkData->swapchainExtent;

    vkCmdSetScissor(commandBuffer, 0, 1, &scissor);

    //NOTE: I'm specifyin the num of verts... lmfao
    vkCmdDraw(commandBuffer, 3, 2, 0, 0);

    vkCmdEndRenderPass(commandBuffer);

    if(vkEndCommandBuffer(commandBuffer) != VK_SUCCESS)
    {
        RV_ERROR("failed to record command buffer!");
    }
}

void rvCreateSyncObjects
(
    EngineData *engine
){
    VkSemaphoreCreateInfo semaphoreInfo = {0};
    semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    VkFenceCreateInfo fenceInfo = {0};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    if((vkCreateSemaphore(engine->vkData->logicalDevice, &semaphoreInfo, 0,
                          &engine->vkData->imageAvailableSemaphore)) != VK_SUCCESS ||
       (vkCreateSemaphore(engine->vkData->logicalDevice, &semaphoreInfo, 0,
                          &engine->vkData->renderFinishedSemaphore)) != VK_SUCCESS
    ){
        RV_ERROR("failed to create semaphores!");
    }

    if((vkCreateFence(engine->vkData->logicalDevice, &fenceInfo, 0,
                      &engine->vkData->inFlightFence)) != VK_SUCCESS
    ){
        RV_ERROR("failed to create fence!");
    }
}
