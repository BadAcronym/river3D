#include "vulkan/vulkan_core.h"

#include "river3D_main.h"
#include "rv_print_macros.h"

#include "pd_dyn_arr.h"

#include <inttypes.h>

s_global VkDynamicState dynamicStates[2] =
{
    VK_DYNAMIC_STATE_VIEWPORT,
    VK_DYNAMIC_STATE_SCISSOR
};

f_internal VkShaderModule createShaderModule
(
    const EngineData *engine,
    StringView       code
){
    VkShaderModuleCreateInfo createInfo = {0};
    createInfo.sType    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = code.size;
    createInfo.pCode    = (const u32*)(code.data);

    VkShaderModule shaderModule = {0};
    VkResult result = vkCreateShaderModule(engine->vkData->logicalDevice,
                                           &createInfo, 0, &shaderModule);
    RV_ASSERT(result == VK_SUCCESS, "failed to create shader module!");

    return shaderModule;
}

void createGraphicsPipeline
(
    EngineData *engine
){
    StringView vertShaderCode = pdSVReadFile("src/shaders/vertTest.vert");
    StringView fragShaderCode = pdSVReadFile("src/shaders/fragTest.frag");

    VkShaderModule vertShaderModule = createShaderModule(engine, vertShaderCode);
    VkShaderModule fragShaderModule = createShaderModule(engine, fragShaderCode);

    VkPipelineShaderStageCreateInfo vertShaderStageCreateInfo = {0};
    vertShaderStageCreateInfo.sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    vertShaderStageCreateInfo.stage  = VK_SHADER_STAGE_VERTEX_BIT;
    vertShaderStageCreateInfo.module = vertShaderModule;
    vertShaderStageCreateInfo.pName  = "main";

    VkPipelineShaderStageCreateInfo fragShaderStageCreateInfo = {0};
    fragShaderStageCreateInfo.sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    fragShaderStageCreateInfo.stage  = VK_SHADER_STAGE_FRAGMENT_BIT;
    fragShaderStageCreateInfo.module = fragShaderModule;
    fragShaderStageCreateInfo.pName  = "main";

    VkPipelineShaderStageCreateInfo shaderStages[] =
    {
        vertShaderStageCreateInfo,
        fragShaderStageCreateInfo
    };

    VkPipelineDynamicStateCreateInfo dynamicStateCreateInfo = {0};
    dynamicStateCreateInfo.sType             = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dynamicStateCreateInfo.dynamicStateCount = (u32)(pdArrSize(dynamicStates));
    dynamicStateCreateInfo.pDynamicStates    = dynamicStates;

    VkVertexInputBindingDescription   *bindingDesc   = getVertexBindingDescription();
    VkVertexInputAttributeDescription *attributeDesc = getVertexAttributeDescriptions();

    VkPipelineVertexInputStateCreateInfo pipelineVISCI = {0};
    pipelineVISCI.sType                           = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    pipelineVISCI.vertexBindingDescriptionCount   = (u32)(pdArrSize(bindingDesc));
    pipelineVISCI.pVertexBindingDescriptions      = bindingDesc;
    pipelineVISCI.vertexAttributeDescriptionCount = (u32)(pdArrSize(attributeDesc));
    pipelineVISCI.pVertexAttributeDescriptions    = attributeDesc;

    VkPipelineInputAssemblyStateCreateInfo pipelineIASCI = {0};
    pipelineIASCI.sType                  = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    pipelineIASCI.topology               = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    pipelineIASCI.primitiveRestartEnable = VK_FALSE;

    VkViewport viewport = {0};
    viewport.x        = 0.0f;
    viewport.y        = 0.0f;
    viewport.width    = (f32)engine->vkData->swapchainExtent.width;
    viewport.height   = (f32)engine->vkData->swapchainExtent.height;
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;

    VkRect2D scissor = {0};
    scissor.extent = engine->vkData->swapchainExtent;

    VkPipelineViewportStateCreateInfo viewportSCI = {0};
    viewportSCI.sType         = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportSCI.viewportCount = 1;
    viewportSCI.scissorCount  = 1;

    VkPipelineRasterizationStateCreateInfo rasterizerSCI = {0};
    rasterizerSCI.sType                   = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterizerSCI.depthClampEnable        = VK_FALSE;
    rasterizerSCI.rasterizerDiscardEnable = VK_FALSE;
    rasterizerSCI.polygonMode             = VK_POLYGON_MODE_FILL;
    rasterizerSCI.lineWidth               = 1.0f;
    rasterizerSCI.cullMode                = VK_CULL_MODE_BACK_BIT;
    rasterizerSCI.frontFace               = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rasterizerSCI.depthBiasEnable         = VK_FALSE;
    rasterizerSCI.depthBiasConstantFactor = 0.0f;
    rasterizerSCI.depthBiasClamp          = 0.0f;
    rasterizerSCI.depthBiasSlopeFactor    = 0.0f;

    VkPipelineMultisampleStateCreateInfo multisampleSCI = {0};
    multisampleSCI.sType                 = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampleSCI.sampleShadingEnable   = VK_FALSE;
    multisampleSCI.rasterizationSamples  = VK_SAMPLE_COUNT_1_BIT;
    multisampleSCI.minSampleShading      = 1.0f;
    multisampleSCI.pSampleMask           = 0;
    multisampleSCI.alphaToCoverageEnable = VK_FALSE;
    multisampleSCI.alphaToOneEnable      = VK_FALSE;

    VkPipelineColorBlendAttachmentState colorBlendAS = {0};
    colorBlendAS.colorWriteMask = VK_COLOR_COMPONENT_R_BIT |
                                  VK_COLOR_COMPONENT_G_BIT |
                                  VK_COLOR_COMPONENT_B_BIT |
                                  VK_COLOR_COMPONENT_A_BIT;
    colorBlendAS.blendEnable    = VK_FALSE;

    VkPipelineColorBlendStateCreateInfo colorBlendCI = {0};
    colorBlendCI.sType           = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlendCI.logicOpEnable   = VK_FALSE;
    colorBlendCI.attachmentCount = 1;
    colorBlendCI.pAttachments    = &colorBlendAS;

    VkPipelineDepthStencilStateCreateInfo depthStencilSCI = {0};
    depthStencilSCI.sType                 = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depthStencilSCI.depthTestEnable       = VK_TRUE;
    depthStencilSCI.depthWriteEnable      = VK_TRUE;
    depthStencilSCI.depthCompareOp        = VK_COMPARE_OP_LESS;
    depthStencilSCI.depthBoundsTestEnable = VK_FALSE;
    depthStencilSCI.minDepthBounds        = 0.0f;
    depthStencilSCI.maxDepthBounds        = 1.0f;
    depthStencilSCI.stencilTestEnable     = VK_FALSE;
    // depthStencilSCI.front                 = {0};
    // depthStencilSCI.back                  = {0};

    VkPipelineLayoutCreateInfo piplelineLayoutCI = {0};
    piplelineLayoutCI.sType          = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    piplelineLayoutCI.setLayoutCount = 1;
    piplelineLayoutCI.pSetLayouts    = &engine->vkData->descriptorSetLayout;

    VkResult result = vkCreatePipelineLayout(engine->vkData->logicalDevice,
                                             &piplelineLayoutCI, 0,
                                             &engine->vkData->graphicsPipelineLayout);

    RV_ASSERT(result == VK_SUCCESS, "failed to create pipeline layout!");

    VkGraphicsPipelineCreateInfo graphicsCI = {0};
    graphicsCI.sType               = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    graphicsCI.stageCount          = 2;
    graphicsCI.pStages             = shaderStages;

    graphicsCI.pVertexInputState   = &vertexInputStateCreateInfo;
    graphicsCI.pInputAssemblyState = &inputAssemblyStateCreateInfo;
    graphicsCI.pViewportState      = &viewportSCI;
    graphicsCI.pRasterizationState = &rasterizerSCI;
    graphicsCI.pMultisampleState   = &multisampleSCI;
    graphicsCI.pDepthStencilState  = &depthStencilSCI;
    graphicsCI.pColorBlendState    = &colorBlendCI;
    graphicsCI.pDynamicState       = &dynamicStateCreateInfo;

    graphicsCI.layout              = engine->vkData->graphicsPipelineLayout;
    graphicsCI.renderPass          = engine->vkData->renderPass;
    graphicsCI.subpass             = 0;

    result = vkCreateGraphicsPipelines(engine->vkData->logicalDevice, VK_NULL_HANDLE, 1,
                                       &graphicsCI, 0,
                                       &engine->vkData->graphicsPipeline);

    RV_ASSERT(result == VK_SUCCESS, "failed to create graphics pipeline!");

    vkDestroyShaderModule(engine->vkData->logicalDevice, vertShaderModule, 0);
    vkDestroyShaderModule(engine->vkData->logicalDevice, fragShaderModule, 0);
}

void createFramebuffers
(
    EngineData *engine
){
    u64 swapSize = pdArrSize(engine->vkData->swapchainImageViews);

    pdArrReserve(engine->vkData->swapchainFramebuffers, swapSize);

    for(u64 i = 0; i < swapSize; ++i)
    {
        VkImageView attachments[2] =
        {
            engine->vkData->swapchainImageViews[i],
            engine->vkData->depthImageView
        };

        VkFramebufferCreateInfo framebufferCI = {0};
        framebufferCI.sType           = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        framebufferCI.renderPass      = engine->vkData->renderPass;
        framebufferCI.attachmentCount = sizeof attachments;
        framebufferCI.pAttachments    = attachments;
        framebufferCI.width           = engine->vkData->swapchainExtent.width;
        framebufferCI.height          = engine->vkData->swapchainExtent.height;
        framebufferCI.layers          = 1;

        VkResult res = vkCreateFramebuffer(engine->vkData->logicalDevice,
                                           &framebufferCI, 0,
                                           &engine->vkData->swapchainFramebuffers[i]);

        RV_ASSERT(res == VK_SUCCESS, "failed to create framebuffer!");
    }
}

void recordCommandBuffer
(
    const EngineData      *engine,
    const VkCommandBuffer *commandBuffer,
    const u32             *imageIndex
){
    VkCommandBufferBeginInfo beginInfo = {0};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    VkResult result = vkBeginCommandBuffer(*commandBuffer, &beginInfo);
    RV_ASSERT(result == VK_SUCCESS, "failed to begin recording command buffer!");

    VkClearValue clearValues[2] = {0};
    clearValues[0].color.float32[3]   = 1.0f;
    clearValues[1].depthStencil.depth = 1.0f;

    VkRenderPassBeginInfo renderPI = {0};
    renderPI.sType             = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    renderPI.renderPass        = engine->vkData->renderPass;
    renderPI.framebuffer       = engine->vkData->swapchainFramebuffers[*imageIndex];
    renderPI.renderArea.extent = engine->vkData->swapchainExtent;
    renderPI.clearValueCount   = sizeof clearValues;
    renderPI.pClearValues      = clearValues;

    vkCmdBeginRenderPass(*commandBuffer, &renderPI, VK_SUBPASS_CONTENTS_INLINE);

    vkCmdBindPipeline(*commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                      engine->vkData->graphicsPipeline);

    VkBuffer vertexBuffers[] =
    {
        engine->vkData->vertexBuffer
    };
    VkDeviceSize offsets[] = {0};
    vkCmdBindVertexBuffers(*commandBuffer, 0, 1, vertexBuffers, offsets);

    vkCmdBindIndexBuffer(*commandBuffer, engine->vkData->vertexBuffer,
                         engine->vkData->vertSize, VK_INDEX_TYPE_UINT32);

    VkViewport viewport = {0};
    viewport.x        = 0.0f;
    viewport.y        = 0.0f;
    viewport.width    = (f32)(engine->vkData->swapchainExtent.width);
    viewport.height   = (f32)(engine->vkData->swapchainExtent.height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;

    vkCmdSetViewport(*commandBuffer, 0, 1, &viewport);

    VkRect2D scissor = {0};
    scissor.extent = engine->vkData->swapchainExtent;

    vkCmdSetScissor(*commandBuffer, 0, 1, &scissor);

    vkCmdBindDescriptorSets(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                            engine->vkData->graphicsPipelineLayout, 0, 1,
                            &engine->vkData->descriptorSets[currentFrame], 0, 0);

    vkCmdDrawIndexed(*commandBuffer, pdArrSize(engine->vkData->vertexIndices),
                     1, 0, 0, 0);

    vkCmdEndRenderPass(*commandBuffer);

    result = vkEndCommandBuffer(*commandBuffer);
    RV_ASSERT(result == VK_SUCCESS, "failed to end recording command buffer!");
}

void createCommandPools
(
    EngineData *engine
){
    VkCommandPoolCreateInfo graphicsPoolInfo = {0};
    graphicsPoolInfo.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    graphicsPoolInfo.flags            = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    graphicsPoolInfo.queueFamilyIndex = engine->vkData->logicalQueueFamilies.graphicsIndex;

    VkResult result = vkCreateCommandPool(engine->vkData->logicalDevice,
                                          &graphicsPoolInfo, 0,
                                          &engine->vkData->graphicsCommandPool);
    RV_ASSERT(result == VK_SUCCESS, "failed to create graphics command pool!");

    VkCommandPoolCreateInfo transferPoolInfo = {0};
    transferPoolInfo.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    transferPoolInfo.flags            = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    transferPoolInfo.queueFamilyIndex = engine->vkData->logicalQueueFamilies.transferIndex;

    result = vkCreateCommandPool(engine->vkData->logicalDevice, &transferPoolInfo, 0,
                                 &engine->vkData->transferCommandPool);
    RV_ASSERT(result == VK_SUCCESS, "failed to create transfer command pool!");
}

VkCommandBuffer setupCommandBuffer
(
    const EngineData *engine,
    VkCommandPool    *commandPool
){
    VkCommandBufferAllocateInfo commandbufAllocInfo = {0};
    commandbufAllocInfo.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    commandbufAllocInfo.level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    commandbufAllocInfo.commandPool        = *commandPool;
    commandbufAllocInfo.commandBufferCount = 1;

    VkCommandBuffer commandBuffer = {0};
    VkResult result = vkAllocateCommandBuffers(engine->vkData->logicalDevice,
                                               &commandbufAllocInfo, &commandBuffer);
    RV_ASSERT(result == VK_SUCCESS, "failed to allocate single time command buffer!");

    VkCommandBufferBeginInfo commandbufBeginInfo = {0};
    commandbufBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    commandbufBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    vkBeginCommandBuffer(commandBuffer, &commandbufBeginInfo);

    return commandBuffer;
}

void flushCommandBuffer
(
    const EngineData      *engine,
    const VkCommandBuffer commandBuffer,
    const VkCommandPool   commandPool,
    const VkQueue         queue
){
    vkEndCommandBuffer(commandBuffer);

    VkSubmitInfo singleTimeSubmitInfo = {0};
    singleTimeSubmitInfo.sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    singleTimeSubmitInfo.commandBufferCount = 1;
    singleTimeSubmitInfo.pCommandBuffers    = &commandBuffer;

    VkFence queueFence = 0;

    VkFenceCreateInfo fenceCI = {0};
    fenceCI.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;

    VkResult result = vkCreateFence(engine->vkData->logicalDevice, &fenceCI, 0, &queueFence);
    RV_ASSERT(result == VK_SUCCESS, "failed to create queue fence!");

    vkQueueSubmit(queue, 1, &singleTimeSubmitInfo, queueFence);

    vkWaitForFences(engine->vkData->logicalDevice, 1, &queueFence, VK_TRUE, UINT64_MAX);

    vkFreeCommandBuffers(engine->vkData->logicalDevice, commandPool, 1, &commandBuffer);
    vkDestroyFence(engine->vkData->logicalDevice, queueFence, 0);
}

void createCommandBuffers
(
    EngineData *engine
){
    pdArrReserve(engine->vkData->commandBuffers, MAX_FRAMES_IN_FLIGHT);

    VkCommandBufferAllocateInfo allocInfo = {0};
    allocInfo.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandPool        = engine->vkData->graphicsCommandPool;
    allocInfo.level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = (u32)(pdArrSize(engine->vkData->commandBuffers));

    VkResult result = vkAllocateCommandBuffers(engine->vkData->logicalDevice, &allocInfo,
                                               engine->vkData->commandBuffers);
    RV_ASSERT(result == VK_SUCCESS, "failed to allocate command buffers!");
}

void cleanupSyncObjects
(
    EngineData *engine
){
    for(u64 i = 0; i < pdArrSize(engine->vkData->swapchainImages); ++i)
    {
        vkDestroySemaphore(engine->vkData->logicalDevice,
                           engine->vkData->iRWSemaphores[i], 0);

        engine->vkData->iRWSemaphores[i] = VK_NULL_HANDLE;
        RV_TRACE("destroyed iRWSemaphore No. %"PRIu64, i);

        vkDestroySemaphore(engine->vkData->logicalDevice, engine->vkData->iRPSemaphores[i], 0);
        engine->vkData->iRPSemaphores[i] = VK_NULL_HANDLE;
        // riverLog("destroyed iRPSemaphore No. %"PRIu64, i);
        RV_TRACE("destroyed iRPSemaphore No. %"PRIu64, i);

        vkDestroyFence(engine->vkData->logicalDevice, engine->vkData->inFlightFences[i], 0);
        engine->vkData->inFlightFences[i] = VK_NULL_HANDLE;
        // riverLog("destroyed inFlightFence No. %"PRIu64, i);
        RV_TRACE("destroyed inFlightFence No. %"PRIu64, i);
    }

    vkDestroySemaphore(engine->vkData->logicalDevice, engine->vkData->acquireSemaphore,
                       0);
    engine->vkData->acquireSemaphore = VK_NULL_HANDLE;
    RV_TRACE("destroyed acquireSemaphore.");
}

void createSyncObjects
(
    EngineData *engine
){
    u64 swapSize = pdArrSize(engine->vkData->swapchainImages);

    // TODO: make these dynamic arrays and set the null handles manually
    pdArrReserve(engine->vkData->iRWSemaphores,  swapSize);
    pdArrReserve(engine->vkData->iRPSemaphores,  swapSize);
    pdArrReserve(engine->vkData->inFlightFences, swapSize);

    memset(engine->vkData->iRWSemaphores,  0, swapSize);
    memset(engine->vkData->iRPSemaphores,  0, swapSize);
    memset(engine->vkData->inFlightFences, 0, swapSize);

    VkSemaphoreCreateInfo semaphoreInfo = {0};
    semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    VkFenceCreateInfo fenceInfo = {0};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    VkResult result = vkCreateSemaphore(engine->vkData->logicalDevice,
                                        &semaphoreInfo, 0,
                                        &engine->vkData->acquireSemaphore);

    RV_ASSERT(result == VK_SUCCESS, "failed to create acquireSemaphore.");

    for(u64 i = 0; i < pdArrSize(engine->vkData->swapchainImages); ++i)
    {
        VkResult result = vkCreateSemaphore(engine->vkData->logicalDevice,
                                            &semaphoreInfo, 0,
                                            &engine->vkData->iRPSemaphores[i]);

        RV_ASSERT(result == VK_SUCCESS,
                  "failed to create imageReadyForPresentSemaphore No. %" PRIu64, i);

        if(engine->vkData->iRWSemaphores[i] == VK_NULL_HANDLE)
        {
            VkResult result = vkCreateSemaphore(engine->vkData->logicalDevice,
                                                &semaphoreInfo,
                                                0,
                                                &engine->vkData->iRWSemaphores[i]);

            RV_ASSERT(result, "failed to create imageReadyForWriteSemaphore No. %"
                      PRIu64, i);
        }

        if(engine->vkData->inFlightFences[i] == VK_NULL_HANDLE)
        {
            VkResult result = vkCreateFence(engine->vkData->logicalDevice, &fenceInfo,
                                            0, &engine->vkData->inFlightFences[i]);
            RV_ASSERT(result == VK_SUCCESS, "failed to create inFlightFence No. %"
                      PRIu64, i);
        }
    }
}

void createDescriptorSetLayout
(
    EngineData *engine
){
    VkDescriptorSetLayoutBinding uniformBufferLB = {0};
    uniformBufferLB.binding            = 0;
    uniformBufferLB.descriptorCount    = 1;
    uniformBufferLB.descriptorType     = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    uniformBufferLB.pImmutableSamplers = 0;
    uniformBufferLB.stageFlags         = VK_SHADER_STAGE_VERTEX_BIT;

    VkDescriptorSetLayoutBinding textureSamplerLB = {0};
    textureSamplerLB.binding            = 1;
    textureSamplerLB.descriptorCount    = 1;
    textureSamplerLB.descriptorType     = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    textureSamplerLB.pImmutableSamplers = 0;
    textureSamplerLB.stageFlags         = VK_SHADER_STAGE_FRAGMENT_BIT;

    VkDescriptorSetLayoutBinding bindings[2] =
    {
        uniformBufferLB,
        textureSamplerLB
    };

    VkDescriptorSetLayoutCreateInfo dscLCI = {0};
    dscLCI.sType        = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    dscLCI.bindingCount = 2;
    dscLCI.pBindings    = bindings;

    VkResult result = vkCreateDescriptorSetLayout(engine->vkData->logicalDevice,
                                                  &dscLCI, 0,
                                                  &engine->vkData->descriptorSetLayout);

    RV_ASSERT(result == VK_SUCCESS, "failed to create descriptor set layout!");
}

void createDescriptorPool
(
    EngineData *engine
){
    VkDescriptorPoolSize poolSizes[2] = {0};
    poolSizes[0].type            = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    poolSizes[0].descriptorCount = (u32)(MAX_FRAMES_IN_FLIGHT);
    poolSizes[1].type            = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    poolSizes[1].descriptorCount = (u32)(MAX_FRAMES_IN_FLIGHT);

    VkDescriptorPoolCreateInfo descriptorPoolCreateInfo = {0};
    descriptorPoolCreateInfo.sType         = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    descriptorPoolCreateInfo.poolSizeCount = (u32)(pdArrSize(poolSizes));
    descriptorPoolCreateInfo.pPoolSizes    = poolSizes;
    descriptorPoolCreateInfo.maxSets       = (u32)(MAX_FRAMES_IN_FLIGHT);
    descriptorPoolCreateInfo.flags         = 0;

    VkResult result = vkCreateDescriptorPool(engine->vkData->logicalDevice,
                                             &descriptorPoolCreateInfo, 0,
                                             &engine->vkData->descriptorPool);
    RV_ASSERT(result == VK_SUCCESS, "failed to create descriptor pool.");
}

void createDescriptorSets
(
    EngineData *engine
){
    VkDescriptorSetLayout *setLayouts = 0;
    pdArrReserve(setLayouts, MAX_FRAMES_IN_FLIGHT);

    for(u08 i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
    {
        pdArrPush(setLayouts, engine->vkData->descriptorSetLayout);
    }

    VkDescriptorSetAllocateInfo descriptorSetAllocInfo = {0};
    descriptorSetAllocInfo.sType              = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    descriptorSetAllocInfo.descriptorPool     = engine->vkData->descriptorPool;
    descriptorSetAllocInfo.descriptorSetCount = (u32)(MAX_FRAMES_IN_FLIGHT);
    descriptorSetAllocInfo.pSetLayouts        = setLayouts;

    pdArrReserve(engine->vkData->descriptorSets, MAX_FRAMES_IN_FLIGHT);
    VkResult result = vkAllocateDescriptorSets(engine->vkData->logicalDevice,
                                               &descriptorSetAllocInfo,
                                               engine->vkData->descriptorSets);

    RV_ASSERT(result == VK_SUCCESS, "failed to allocate descriptor sets!");

    for(size i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
    {
        VkDescriptorBufferInfo descriptorBufferInfo = {0};
        descriptorBufferInfo.buffer = engine->vkData->uniformBuffers[i];
        descriptorBufferInfo.offset = 0;
        descriptorBufferInfo.range  = sizeof(UniformBufferObject);

        VkDescriptorImageInfo descriptorImageInfo = {0};
        descriptorImageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        descriptorImageInfo.imageView   = engine->vkData->textureImageView;
        descriptorImageInfo.sampler     = engine->vkData->textureSampler;

        VkWriteDescriptorSet uniformWriteDescriptorSet = {0};
        uniformWriteDescriptorSet.sType            = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        uniformWriteDescriptorSet.dstSet           = engine.descriptorSets[i];
        uniformWriteDescriptorSet.dstBinding       = 0;
        uniformWriteDescriptorSet.dstArrayElement  = 0;
        uniformWriteDescriptorSet.descriptorType   = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        uniformWriteDescriptorSet.descriptorCount  = 1;
        uniformWriteDescriptorSet.pBufferInfo      = &descriptorBufferInfo;
        uniformWriteDescriptorSet.pImageInfo       = 0;
        uniformWriteDescriptorSet.pTexelBufferView = 0;

        VkWriteDescriptorSet samplerWriteDescriptorSet = {0};
        samplerWriteDescriptorSet.sType            = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        samplerWriteDescriptorSet.dstSet           = engine.descriptorSets[i];
        samplerWriteDescriptorSet.dstBinding       = 1;
        samplerWriteDescriptorSet.dstArrayElement  = 0;
        samplerWriteDescriptorSet.descriptorType   = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        samplerWriteDescriptorSet.descriptorCount  = 1;
        samplerWriteDescriptorSet.pBufferInfo      = 0;
        samplerWriteDescriptorSet.pImageInfo       = &descriptorImageInfo;
        samplerWriteDescriptorSet.pTexelBufferView = 0;

        VkWriteDescriptorSet descriptorSetWrites[2] =
        {
            uniformWriteDescriptorSet,
            samplerWriteDescriptorSet
        };

        vkUpdateDescriptorSets(engine->vkData->logicalDevice,
                               (u32)(pdArrSize(descriptorSetWrites)),
                               descriptorSetWrites, 0, 0);
    }
}
