#include "river3D_main.h"
#include "river3D_vulkan.h"
#include "rv_print_macros.h"

#include "pd_dyn_arr.h"
#include "pd_int_types.h"
#include "pd_string_view.h"

f_internal VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback
(
    VkDebugUtilsMessageSeverityFlagBitsEXT     messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT            messageType,
    const VkDebugUtilsMessengerCallbackDataEXT *pCallbackData,
    void                                       *pUserData
){
    RV_ERROR("validation layer: %s", pCallbackData->pMessage);
    return VK_FALSE;
}

f_internal VkResult CreateDebugUtilsMessengerEXT
(
    VkInstance                               instance,
    const VkDebugUtilsMessengerCreateInfoEXT *pCreateInfo,
    const VkAllocationCallbacks              *pAllocator,
    VkDebugUtilsMessengerEXT                 *pDebugMessenger
){
    vkCreateMsgr func =
        (vkCreateMsgr)vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");
    if(func)
    {
        return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
    }
    else
    {
        return VK_ERROR_EXTENSION_NOT_PRESENT;
    }
}

f_internal StringView* getRequiredExtensions
(
    void
){
    StringView *extensions = 0;

    // TODO: need to figure out what other extensions I'll need instead
    // u32 glfwExtensionCount = 0;
    // const char** glfwExtensions;
    //
    // glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
    // pdArrReserve(extensions, glfwExtensions + glfwExtensionCount);

    #ifdef DEBUG
        StringView debugUtils = pdCstrSV(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        pdArrPush(extensions, debugUtils);
    #endif

    return extensions;
}

f_internal bool checkValidationLayerSupport
(
    void
){
    u32 layerCount = 0;
    vkEnumerateInstanceLayerProperties(&layerCount, 0);

    VkLayerProperties layers[layerCount];
    vkEnumerateInstanceLayerProperties(&layerCount, layers);

    for(u64 i = 0; i < VALIDATION_LAYER_COUNT; ++i)
    {
        StringView needed = pdCstrSV(validationLayers[i]);
        for(u64 j = 0; j < layerCount; ++j)
        {
            StringView curr = pdCstrSV(layers[j].layerName);
            if(pdSVSame(curr, needed))
            {
                goto layerFound;
            }
        }

        RV_WARN("validation layer '"PRI_SV"' support missing.", ARG_SV(needed));
        goto notFound;

    layerFound:
        continue;
    }

    return true;

notFound:
    return false;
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

f_internal bool checkInstanceExtensions
(
    StringView            *requiredExt,
    VkExtensionProperties *instanceExt
){
    RV_DEBUG("Present:");
    for(u64 i = 0, N = pdArrSize(instanceExt); i < N; ++i)
    {
        RV_DEBUG("%s", instanceExt[i].extensionName);
    }

    RV_DEBUG("Required:");
    for(u64 i = 0, N = pdArrSize(requiredExt); i < N; ++i)
    {
        bool extFound = false;
        for(u64 j = 0, N = pdArrSize(instanceExt); j < N; ++j)
        {
            StringView curr = pdCstrSV(instanceExt[i].extensionName);
            if(pdSVSame(requiredExt[i], curr))
            {
                RV_DEBUG("found:\t"PRI_SV, ARG_SV(requiredExt[i]));
                extFound = true;
                break;
            }
        }
        if(!extFound)
        {
            RV_DEBUG("not found:\t"PRI_SV, ARG_SV(requiredExt[i]));
            return false;
        }
    }

    return false;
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
    appInfo.pApplicationName   = "river3D engine test";
    appInfo.applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0);
    appInfo.pEngineName        = "river3D";
    appInfo.engineVersion      = VK_MAKE_API_VERSION(0, 1, 0, 0);
    appInfo.apiVersion         = VK_API_VERSION_1_0;

    u32 instanceExtensionCount = 0;
    vkEnumerateInstanceExtensionProperties(0, &instanceExtensionCount, 0);
    VkExtensionProperties instanceExtensions[instanceExtensionCount];
    vkEnumerateInstanceExtensionProperties(0, &instanceExtensionCount,
                                           instanceExtensions);

    StringView *requiredExtensions = getRequiredExtensions();
    if(checkInstanceExtensions(requiredExtensions, instanceExtensions))
    {
        RV_DEBUG("All required extensions are present.");
    }
    else
    {
        RV_ERROR("extensions required, but not available!");
    }

    VkInstanceCreateInfo createInfo = {0};
    createInfo.sType                   = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo        = &appInfo;
    createInfo.enabledExtensionCount   = (u32)(pdArrSize(requiredExtensions));

    // FIXME: turn into buffer of const char *?
    createInfo.ppEnabledExtensionNames = requiredExtensions;
    createInfo.enabledLayerCount       = 0;

    VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo = {0};
    #ifdef DEBUG
        createInfo.enabledLayerCount   = (u32)(pdArrSize(validationLayers));
        createInfo.ppEnabledLayerNames = validationLayers;

        populateDebugMessengerCreateInfo(&debugCreateInfo);
        createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT*)&debugCreateInfo;
    #else
        createInfo.enabledLayerCount = 0;
        createInfo.pNext = 0;
    #endif

    if(vkCreateInstance(&createInfo, 0, &engine->vkData->instance) != VK_SUCCESS)
    {
        RV_ERROR("failed to create instance.");
    }
    else
    {
        RV_DEBUG("Successfully created instance.");
    }
}

#ifdef DEBUG
void rvSetupDebugMessenger
(
    EngineData *engine
){
    VkDebugUtilsMessengerCreateInfoEXT createInfo = {0};
    populateDebugMessengerCreateInfo(&createInfo);

    VkResult result = CreateDebugUtilsMessengerEXT(engine->vkData->instance,
                                                   &createInfo, 0,
                                                   &engine->vkData->debugMessenger);
    RV_ASSERT(result == VK_SUCCESS, "failed to set up debug messenger.");
}
#endif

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
    if(glfwCreateWindowSurface(engine->vkData->instance, engine->window, 0,
                               &engine->vkData->surface) != VK_SUCCESS
    ){
        RV_ERROR("failed to create window surface!");
    }
    else
    {
        RV_DEBUG("Successfully created window surface.");
    }
}

void rvCreateFramebuffers
(
    EngineData *engine
){
    pdArrReserve(engine->vkData->swapchainFramebuffers,
                 pdArrSize(engine->vkData->swapchainImageViews));

    for(u64 i = 0; i < pdArrSize(engine->vkData->swapchainImageViews); ++i)
    {
        VkImageView attachments[] = { swapchainImageViews[i] };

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
    // TESTING: unsure
    // allocInfo.commandPool        = pipeline::commandPool;
    allocInfo.commandPool        = engine->vkData->graphicsCommandPool;
    allocInfo.level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = 1;

    // TESTING: unsure what the pipeline command buffer is here
    if(vkAllocateCommandBuffers(engine->vkData->logicalDevice, &allocInfo,
                                &pipeline::commandBuffer) != VK_SUCCESS)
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
       (vkCreateSemaphore(engine->vkData->logicalDevice, &semaphoreInfo, 0, &renderFinishedSemaphore)) != VK_SUCCESS
    ){
        RV_ERROR("failed to create semaphores!");
    }
    else
    {
        RV_DEBUG("Successfully created semaphores.");
    }

    if((vkCreateFence(engine->vkData->logicalDevice, &fenceInfo, 0,
                      &engine->vkData->inFlightFence)) != VK_SUCCESS
    ){
        RV_ERROR("failed to create fence!");
    }
    else
    {
        RV_DEBUG("Successfully created fence.");
    }
}
