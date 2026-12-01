#include "river3D_main.h"
#include "river3D_vulkan.h"
#include "rv_print_macros.h"

#include "vertstream.h"

#include "pd_dyn_arr.h"

#include <vulkan/vulkan_core.h>

void loadModel
(
    EngineData *engine,
    StringView modelPath
){
    // std::vector<tinyobj::shape_t> shapes;
    // std::vector<tinyobj::material_t> materials;

    char modelBuf[4096];
    pdSVCstr(modelPath, modelBuf);
    VSModel model = vsReadModel(modelBuf);

    // bool result = tinyobj::LoadObj(&attributes, &shapes, &materials, &warn, &error,
    //                                modelPath.string().c_str());
    // RV_ASSERT(result, (warn + error));

    // std::unordered_map<Vertex, u32> uniqueVertices = {0};

    // FIXME: to be honest, I'm unsure how to even load this right now.

    // for(const tinyobj::shape_t &shape : shapes)
    for(u64 i = 0; i < pdArrSize(model.meshes); ++i)
    {
        VSMesh *mesh = &model.meshes[i];
        // for(const tinyobj::index_t &index : shape.mesh.indices)
        for(u64 j = 0; j < pdArrSize(mesh->faces); ++j)
        {
            // Vertex vertex = {0};
            //
            // vertex.x = mesh->vertices[index].x;
            // vertex.y = mesh->vertices[index].y;
            // vertex.z = mesh->vertices[index].z - 0.25; // what?
            //
            // vertex.textureX =        mesh->texCoords[index.texIndex].x;
            // vertex.textureY = 1.0f - mesh->texCoords[index.texIndex].y;
            //
            // vertex.colour = { 1.0f, 1.0f, 1.0f };
            //
            // if(!uniqueVertices.contains(vertex))
            // {
            //     uniqueVertices[vertex] = (u32)(pdArrSize(engine->vkData->vertices));
            //     pdArrPush(engine->vkData->vertices, vertex);
            // }
            //
            // pdArrPush(engine->vkData->vertexIndices, uniqueVertices[vertex]);
        }
    }
}

VkVertexInputBindingDescription getVertexBindingDescription
(
    void
){
    VkVertexInputBindingDescription bindingDesc = {0};
    bindingDesc.binding   = 0;
    bindingDesc.stride    = sizeof(Vertex);
    bindingDesc.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

    return bindingDesc;
}

VkVertexInputAttributeDescription* getVertexAttributeDescriptions
(
    void
){
    VkVertexInputAttributeDescription *attributeDescriptions =
        malloc(3 * sizeof(VkVertexInputAttributeDescription));

    attributeDescriptions[0].binding  = 0;
    attributeDescriptions[0].location = 0;
    attributeDescriptions[0].format   = VK_FORMAT_R32G32B32_SFLOAT;
    attributeDescriptions[0].offset   = RV_OFFSET_VERTEX_POS;

    attributeDescriptions[1].binding  = 0;
    attributeDescriptions[1].location = 1;
    attributeDescriptions[1].format   = VK_FORMAT_R32G32B32_SFLOAT;
    attributeDescriptions[1].offset   = RV_OFFSET_VERTEX_COLOUR;

    attributeDescriptions[2].binding  = 0;
    attributeDescriptions[2].location = 2;
    attributeDescriptions[2].format   = VK_FORMAT_R32G32_SFLOAT;
    attributeDescriptions[2].offset   = RV_OFFSET_VERTEX_TEXTURE;

    return attributeDescriptions;
}

u32 findSuitableMemoryType
(
    const EngineData            *engine,
    const u32                   *typeFilter,
    const VkMemoryPropertyFlags *flags
){
    for(u32 i = 0; i < engine->vkData->deviceMemoryProperties.memoryTypeCount; ++i)
    {
        if(*typeFilter & (1 << i) &&
          ((engine->vkData->deviceMemoryProperties.memoryTypes[i].propertyFlags &
            *flags) == *flags)
        ){
            return i;
        }
    }

    RV_ERROR("failed to find suitable memory type!");
    return U32MAX;
}

void createBuffer
(
    const EngineData            *engine,
    const VkDeviceSize          bufferSize,
    const VkBufferUsageFlags    usageFlags,
    const VkMemoryPropertyFlags memPropFlags,
    VkBuffer                    buffer,
    VkDeviceMemory              *bufferMemory,
    const u32                   *uniqueQueueFamilies
){
    VkBufferCreateInfo bufferInfo = {0};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size  = bufferSize;
    bufferInfo.usage = usageFlags;

    if(pdArrSize(uniqueQueueFamilies) > 1)
    {
        bufferInfo.sharingMode = VK_SHARING_MODE_CONCURRENT;
    }
    else
    {
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }

    u32 *queueFamilyIndices = 0;

    for(i64 i = 0; i < pdArrSize(uniqueQueueFamilies); ++i)
    {
        pdArrPush(queueFamilyIndices, uniqueQueueFamilies[i]);
    }

    bufferInfo.queueFamilyIndexCount = (u32)(pdArrSize(queueFamilyIndices));
    bufferInfo.pQueueFamilyIndices   = queueFamilyIndices;

    VkResult result = vkCreateBuffer(engine->vkData->logicalDevice, &bufferInfo, 0,
                                     &buffer);
    RV_ASSERT(result == VK_SUCCESS, "failed to create buffer!");

    VkMemoryRequirements memRequirements;
    vkGetBufferMemoryRequirements(engine->vkData->logicalDevice, buffer,
                                  &memRequirements);

    VkMemoryAllocateInfo allocInfo = {0};
    allocInfo.sType           = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize  = memRequirements.size;
    allocInfo.memoryTypeIndex = findSuitableMemoryType(engine,
                                                       &memRequirements.memoryTypeBits,
                                                       &memPropFlags);

    result = vkAllocateMemory(engine->vkData->logicalDevice, &allocInfo, 0,
                              bufferMemory);
    RV_ASSERT(result == VK_SUCCESS, "failed to allocate buffer!");

    vkBindBufferMemory(engine->vkData->logicalDevice, buffer, *bufferMemory, 0);
}

f_internal void copyBuffer
(
    EngineData         *engine,
    const VkBuffer     *srcBuffer,
    const VkBuffer     *dstBuffer,
    const VkDeviceSize *bufferSize
){
    VkCommandBuffer commandBuffer =
        setupCommandBuffer(engine, &engine->vkData->transferCommandPool);

    VkBufferCopy transferCopyRegion = {0};
    transferCopyRegion.size      = *bufferSize;
    transferCopyRegion.srcOffset = 0;
    transferCopyRegion.dstOffset = 0;

    vkCmdCopyBuffer(commandBuffer, *srcBuffer, *dstBuffer, 1, &transferCopyRegion);

    flushCommandBuffer(engine, &commandBuffer,
                       &engine->vkData->transferCommandPool,
                       &engine->vkData->transferQueue);
}

void createVertexBuffer
(
    EngineData *engine
){
    engine->vkData->vertSize = sizeof(engine->vkData->vertices[0]) *
        pdArrSize(engine->vkData->vertices);
    VkDeviceSize indexSize = sizeof(engine->vkData->vertexIndices[0]) *
                                    pdArrSize(engine->vkData->vertexIndices);

    VkDeviceSize bufferSize = engine->vkData->vertSize + indexSize;

    VkBuffer       stagingBuffer       = {0};
    VkDeviceMemory stagingBufferMemory = {0};

    u32 queueFamilies[2] =
    {
        engine->vkData->logicalQueueFamilies.graphicsIndex,
        engine->vkData->logicalQueueFamilies.transferIndex
    };

    createBuffer(engine, bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                 VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                 stagingBuffer,
                 &stagingBufferMemory,
                 queueFamilies);

    void* data = 0;

    vkMapMemory(engine->vkData->logicalDevice, stagingBufferMemory, 0,
                engine->vkData->vertSize, 0, &data);
    memcpy(data, engine->vkData->vertices, (size)(engine->vkData->vertSize));
    vkUnmapMemory(engine->vkData->logicalDevice, stagingBufferMemory);

    vkMapMemory(engine->vkData->logicalDevice, stagingBufferMemory,
                engine->vkData->vertSize, indexSize, 0, &data);
    memcpy(data, engine->vkData->vertexIndices, (size)(indexSize));
    vkUnmapMemory(engine->vkData->logicalDevice, stagingBufferMemory);

    createBuffer(engine, bufferSize,
                 VK_BUFFER_USAGE_TRANSFER_DST_BIT  |
                 VK_BUFFER_USAGE_VERTEX_BUFFER_BIT |
                 VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
                 VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                 engine->vkData->vertexBuffer,
                 &engine->vkData->vertexBufferMemory, queueFamilies);

    copyBuffer(engine, &stagingBuffer, &engine->vkData->vertexBuffer, &bufferSize);

    vkDestroyBuffer(engine->vkData->logicalDevice, stagingBuffer, 0);
    vkFreeMemory(engine->vkData->logicalDevice, stagingBufferMemory, 0);
}

void createUniformBuffers
(
    EngineData *engine
){
    VkDeviceSize uniformBufferSize = sizeof(UniformBufferObject);

    pdArrReserve(engine->vkData->uniformBuffers, MAX_FRAMES_IN_FLIGHT);
    pdArrReserve(engine->vkData->uniformBuffersMemory, MAX_FRAMES_IN_FLIGHT);
    pdArrReserve(engine->vkData->uniformBuffersMapped, MAX_FRAMES_IN_FLIGHT);

    for(size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
    {
        u32 uniqueFamilyIndices[2] =
        {
            engine->vkData->logicalQueueFamilies.graphicsIndex,
            engine->vkData->logicalQueueFamilies.presentIndex
        };

        createBuffer(engine, uniformBufferSize,
                     VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                     VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                     VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                     engine->vkData->uniformBuffers[i],
                     &engine->vkData->uniformBuffersMemory[i],
                     uniqueFamilyIndices);

        vkMapMemory(engine->vkData->logicalDevice,
                    engine->vkData->uniformBuffersMemory[i], 0,
                    uniformBufferSize, 0,
                    &engine->vkData->uniformBuffersMapped[i]);
    };
}

void updateUniformBuffer
(
    EngineData *engine,
    u32        currentImage //redundant?
){
    v_persistent u64 startTime = rvQueryMonotonic();

    u64 currentTime = rvQueryMonotonic();
    f32 time = (f32)(currentTime - startTime);

    // FIXME: these whole shenanigans. ugh
    UniformBufferObject uniformBuffer = {0};
    uniformBuffer.model      = glm::rotate(glm::mat4(1.0f), time * glm::radians(20.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    uniformBuffer.view       = glm::lookAt(glm::vec3(1.0f, 0.0f, 0.3f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    uniformBuffer.projection = glm::perspective(glm::radians(35.0f),
                                                engine.swapchainExtent.width / (f32)(engine.swapchainExtent.height),
                                                0.1f, 256.0f);

    uniformBuffer.projection[1][1] *= -1;

    memcpy(&engine->vkData->uniformBuffersMapped[currentImage],
           &uniformBuffer, sizeof(uniformBuffer));
}

VkFormat findSupportedFormat
(
    const EngineData           *engine,
    const VkFormat             *candidates,
    const VkImageTiling        tiling,
    const VkFormatFeatureFlags features
){
    for(u64 i = 0; i < pdArrSize(candidates); ++i)
    {
        VkFormatProperties props = {0};
        vkGetPhysicalDeviceFormatProperties(engine->vkData->physicalDevice,
                                            candidates[i], &props);

        if(tiling == VK_IMAGE_TILING_LINEAR &&
          ((props.linearTilingFeatures & features) == features)
        ){
            return candidates[i];
        }
        else if(tiling == VK_IMAGE_TILING_OPTIMAL &&
               ((props.optimalTilingFeatures & features) == features)
        ){
            return candidates[i];
        }
    }

    RV_ERROR("failed to find supported format!");
    return VK_FORMAT_MAX_ENUM;
}

void createDepthResources
(
    EngineData *engine
){
    VkFormat candidates[3] =
    {
        VK_FORMAT_D32_SFLOAT,
        VK_FORMAT_D32_SFLOAT_S8_UINT,
        VK_FORMAT_D24_UNORM_S8_UINT
    };

    const VkFormat depthFormat =
        findSupportedFormat(engine, candidates, VK_IMAGE_TILING_OPTIMAL,
                            VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT);
    createImage(engine,
                &engine->vkData->swapchainExtent.width,
                &engine->vkData->swapchainExtent.height,
                1, depthFormat,
                VK_IMAGE_TILING_OPTIMAL,
                VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
                VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                engine->vkData->depthImage,
                engine->vkData->depthImageMemory);

    engine->vkData->depthImageView = createImageView(engine,
                                                     &engine->vkData->depthImage,
                                                     1,
                                                     depthFormat,
                                                     VK_IMAGE_ASPECT_DEPTH_BIT);

    transitionImageLayout(engine, engine->vkData->depthImage, 1, depthFormat,
                          VK_IMAGE_LAYOUT_UNDEFINED,
                          VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
}
