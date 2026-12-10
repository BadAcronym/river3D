#include "river3D_main.h"
#include "river3D_vulkan.h"
#include "rv_print_macros.h"

#include "imgsurf_main.h"

#include "pd_dyn_arr.h"

#include <math.h>
#include <vulkan/vulkan_core.h>

f_internal void copyBufferToImage
(
    EngineData     *engine,
    const VkBuffer buffer,
    const VkImage  image,
    const u32      width,
    const u32      height
){
    VkCommandBuffer commandBuffer =
        setupCommandBuffer(engine, engine->vkData->graphicsCommandPool);

    VkBufferImageCopy region = {0};
    region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    region.imageSubresource.layerCount = 1;
    region.imageExtent.width           = width;
    region.imageExtent.height          = height;
    region.imageExtent.depth           = 1;

    vkCmdCopyBufferToImage(commandBuffer, buffer, image,
                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

    flushCommandBuffer(engine, commandBuffer, engine->vkData->graphicsCommandPool,
                       engine->vkData->graphicsQueue);
}

void transitionImageLayout
(
    EngineData          *engine,
    const VkImage       image,
    const u32           mipLevels,
    const VkFormat      format,
    const VkImageLayout oldLayout,
    const VkImageLayout newLayout
){
    VkCommandBuffer commandBuffer =
        setupCommandBuffer(engine, engine->vkData->graphicsCommandPool);

    VkImageMemoryBarrier barrier = {0};
    barrier.sType                = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.oldLayout            = oldLayout;
    barrier.newLayout            = newLayout;
    barrier.srcQueueFamilyIndex  = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex  = VK_QUEUE_FAMILY_IGNORED;
    barrier.image                = image;

    if(newLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL)
    {
        barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;

        if(format == VK_FORMAT_D32_SFLOAT_S8_UINT ||
           format == VK_FORMAT_D24_UNORM_S8_UINT
        ){
            barrier.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
        }
    }
    else
    {
        barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    }

    barrier.subresourceRange.levelCount = mipLevels;
    barrier.subresourceRange.layerCount = 1;

    VkPipelineStageFlags sourceStage      = VK_PIPELINE_STAGE_FLAG_BITS_MAX_ENUM;
    VkPipelineStageFlags destinationStage = VK_PIPELINE_STAGE_FLAG_BITS_MAX_ENUM;

    if(oldLayout == VK_IMAGE_LAYOUT_UNDEFINED &&
       newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
    ){
        barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

        sourceStage      = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
        destinationStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
    }
    else if(oldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL &&
            newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
    ){
        barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

        sourceStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        destinationStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
    }
    else if(oldLayout == VK_IMAGE_LAYOUT_UNDEFINED &&
            newLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL)
    {
        barrier.srcAccessMask = 0;
        barrier.dstAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
                                VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

        sourceStage      = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
        destinationStage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
    }
    else
    {
        RV_ERROR("unsupported layout transition!");
        return;
    }

    vkCmdPipelineBarrier(commandBuffer, sourceStage, destinationStage, 0, 0, 0, 0, 0, 1,
                         &barrier);

    flushCommandBuffer(engine, commandBuffer, engine->vkData->graphicsCommandPool,
                       engine->vkData->graphicsQueue);
}

f_internal void generateMipmaps
(
    EngineData    *engine,
    const VkImage image,
    const u32     mipLevels,
    const u32     texWidth,
    const u32     texHeight
){
    VkCommandBuffer commandBuffer =
        setupCommandBuffer(engine, engine->vkData->graphicsCommandPool);

    VkImageMemoryBarrier imgMB = {0};
    imgMB.sType                           = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    imgMB.image                           = image;
    imgMB.srcQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
    imgMB.dstQueueFamilyIndex             = VK_QUEUE_FAMILY_IGNORED;
    imgMB.subresourceRange.aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT;
    imgMB.subresourceRange.baseArrayLayer = 0;
    imgMB.subresourceRange.layerCount     = 1;
    imgMB.subresourceRange.levelCount     = 1;

    i32 mipWidth  = texWidth;
    i32 mipHeight = texHeight;

    for(u32 i = 1; i < mipLevels; ++i)
    {
        imgMB.subresourceRange.baseMipLevel = i - 1;
        imgMB.oldLayout                     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        imgMB.newLayout                     = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        imgMB.srcAccessMask                 = VK_ACCESS_TRANSFER_WRITE_BIT;
        imgMB.dstAccessMask                 = VK_ACCESS_TRANSFER_READ_BIT;

        vkCmdPipelineBarrier(commandBuffer, VK_PIPELINE_STAGE_TRANSFER_BIT,
                             VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, 0, 0, 0, 1, &imgMB);

        VkImageBlit imageBlit = {0};
        // imageBlit.srcOffsets[0]              = {0, 0, 0};
        imageBlit.srcOffsets[1].x               = mipWidth;
        imageBlit.srcOffsets[1].y               = mipHeight;
        imageBlit.srcOffsets[1].z               = 1;
        imageBlit.srcSubresource.aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT;
        imageBlit.srcSubresource.mipLevel       = i - 1;
        imageBlit.srcSubresource.baseArrayLayer = 0;
        imageBlit.srcSubresource.layerCount     = 1;
        // imageBlit.dstOffsets[0]              = {0, 0, 0};
        imageBlit.dstOffsets[1].x               = mipWidth  > 1 ? mipWidth / 2 : 1;
        imageBlit.dstOffsets[1].y               = mipHeight > 1 ? mipHeight / 2 : 1;
        imageBlit.dstOffsets[1].z               = 1;
        imageBlit.dstSubresource.aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT;
        imageBlit.dstSubresource.mipLevel       = i;
        imageBlit.dstSubresource.baseArrayLayer = 0;
        imageBlit.dstSubresource.layerCount     = 1;

        vkCmdBlitImage(commandBuffer, image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                       image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &imageBlit,
                       VK_FILTER_LINEAR);

        imgMB.oldLayout     = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        imgMB.newLayout     = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        imgMB.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
        imgMB.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

        vkCmdPipelineBarrier(commandBuffer, VK_PIPELINE_STAGE_TRANSFER_BIT,
                             VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0, 0, 0, 0, 0,
                             1, &imgMB);

        if(mipWidth > 1)
        {
            mipWidth /= 2;
        }

        if(mipHeight > 1)
        {
            mipHeight /= 2;
        }
    }

    imgMB.subresourceRange.baseMipLevel = mipLevels - 1;
    imgMB.oldLayout                     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    imgMB.newLayout                     = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    imgMB.srcAccessMask                 = VK_ACCESS_TRANSFER_WRITE_BIT;
    imgMB.dstAccessMask                 = VK_ACCESS_SHADER_READ_BIT;

    vkCmdPipelineBarrier(commandBuffer, VK_PIPELINE_STAGE_TRANSFER_BIT,
                         VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0, 0, 0, 0, 0,
                         1, &imgMB);

    flushCommandBuffer(engine, commandBuffer, engine->vkData->graphicsCommandPool,
                       engine->vkData->graphicsQueue);
}

void createTextureImage
(
    EngineData *engine,
    StringView path
){
    char pathBuf[4096];
    pdSVCstr(path, pathBuf);

    u32 texWidth  = 0;
    u32 texHeight = 0;
    u64 bytesRead = 0;

    u08 *pixels = imLoadFile(pathBuf, &texWidth, &texHeight, IM_CHANNELS_4, 8, &bytesRead);
    if(!pixels)
    {
        RV_ERROR("failed to load texture image '%s'.", pathBuf);
    }

    if(texWidth > texHeight)
    {
        engine->vkData->mipLevels = (u32)log2(texWidth) + 1;
    }
    else
    {
        engine->vkData->mipLevels = (u32)log2(texHeight) + 1;
    }

    VkDeviceSize imageSize = texWidth * texHeight * 4;

    u32 *uniqueFamilyIndices = 0;
    if(engine->vkData->logicalQueueFamilies.graphicsIndex !=
       engine->vkData->logicalQueueFamilies.transferIndex
    ){
        pdArrPush(uniqueFamilyIndices, engine->vkData->logicalQueueFamilies.graphicsIndex);
        pdArrPush(uniqueFamilyIndices, engine->vkData->logicalQueueFamilies.transferIndex);
    }
    else
    {
        pdArrPush(uniqueFamilyIndices, engine->vkData->logicalQueueFamilies.graphicsIndex);
    }

    VkBuffer stagingBuffer = {0};
    VkDeviceMemory stagingBufferMemory = {0};

    createBuffer(engine, imageSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                 VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                 stagingBuffer, stagingBufferMemory, uniqueFamilyIndices);

    void *data = 0;
    vkMapMemory(engine->vkData->logicalDevice, stagingBufferMemory, 0, imageSize, 0,
                &data);
    memcpy(data, pixels, (size)(imageSize));
    vkUnmapMemory(engine->vkData->logicalDevice, stagingBufferMemory);

    free(pixels);

    createImage(engine, texWidth, texHeight, engine->vkData->mipLevels,
                VK_FORMAT_R8G8B8A8_SRGB,
                VK_IMAGE_TILING_OPTIMAL,
                VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
                VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                VK_IMAGE_USAGE_SAMPLED_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                engine->vkData->textureImage, engine->vkData->textureImageMemory);

    transitionImageLayout(engine, engine->vkData->textureImage,
                          engine->vkData->mipLevels,
                          VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_LAYOUT_UNDEFINED,
                          VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

    copyBufferToImage(engine, stagingBuffer, engine->vkData->textureImage,
                      texWidth, texHeight);

    generateMipmaps(engine, engine->vkData->textureImage, engine->vkData->mipLevels,
                    texWidth, texHeight);

    vkDestroyBuffer(engine->vkData->logicalDevice, stagingBuffer, 0);
    vkFreeMemory(engine->vkData->logicalDevice, stagingBufferMemory, 0);

    engine->vkData->textureImageView =
        createImageView(engine, engine->vkData->textureImage, engine->vkData->mipLevels,
                        VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_ASPECT_COLOR_BIT);
}

void createImage
(
    const EngineData            *engine,
    const u32                   width,
    const u32                   height,
    const u32                   mipLevels,
    const VkFormat              format,
    const VkImageTiling         tiling,
    const VkImageUsageFlags     usage,
    const VkMemoryPropertyFlags memPropFlags,
    VkImage                     image,
    VkDeviceMemory              imageMem
){
    VkImageCreateInfo imageCI = {0};
    imageCI.sType         = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageCI.imageType     = VK_IMAGE_TYPE_2D;
    imageCI.extent.width  = width;
    imageCI.extent.height = height;
    imageCI.extent.depth  = 1;
    imageCI.mipLevels     = mipLevels;
    imageCI.arrayLayers   = 1;
    // in an edge case, this format might not be supported.
    // conversions will be done eventually
    imageCI.format        = format;
    imageCI.tiling        = tiling;
    imageCI.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    imageCI.usage         = usage;
    imageCI.sharingMode   = VK_SHARING_MODE_EXCLUSIVE;
    imageCI.samples       = VK_SAMPLE_COUNT_1_BIT;
    imageCI.flags         = 0;

    VkResult result = vkCreateImage(engine->vkData->logicalDevice, &imageCI, 0, &image);
    RV_ASSERT(result == VK_SUCCESS, "failed to create image!");

    VkMemoryRequirements imageMemRequirements;
    vkGetImageMemoryRequirements(engine->vkData->logicalDevice, image,
                                 &imageMemRequirements);

    VkMemoryAllocateInfo mAllocInfo = {0};
    mAllocInfo.sType           = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    mAllocInfo.allocationSize  = imageMemRequirements.size;
    mAllocInfo.memoryTypeIndex =
        findSuitableMemoryType(engine, imageMemRequirements.memoryTypeBits,
                               memPropFlags);

    result = vkAllocateMemory(engine->vkData->logicalDevice, &mAllocInfo, 0, &imageMem);
    RV_ASSERT(result == VK_SUCCESS, "failed to allocate image memory!");

    vkBindImageMemory(engine->vkData->logicalDevice, image, imageMem, 0);
}

VkImageView createImageView
(
    const EngineData         *engine,
    const VkImage            image,
    const u32                mipLevels,
    const VkFormat           format,
    const VkImageAspectFlags aspectFlags
){
    VkImageViewCreateInfo viewCI = {0};
    viewCI.sType                           = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    viewCI.image                           = image;
    viewCI.viewType                        = VK_IMAGE_VIEW_TYPE_2D;
    viewCI.format                          = format;
    viewCI.subresourceRange.aspectMask     = aspectFlags;
    viewCI.subresourceRange.baseMipLevel   = 0;
    viewCI.subresourceRange.levelCount     = mipLevels;
    viewCI.subresourceRange.baseArrayLayer = 0;
    viewCI.subresourceRange.layerCount     = 1;

    VkImageView imageView;

    VkResult result = vkCreateImageView(engine->vkData->logicalDevice, &viewCI, 0,
                                        &imageView);
    RV_ASSERT(result == VK_SUCCESS, "failed to create texture image view!");

    return imageView;
}

void createTextureSampler
(
    EngineData *engine
){
    VkSamplerCreateInfo samplerCI = {0};
    samplerCI.sType                   = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    samplerCI.magFilter               = VK_FILTER_LINEAR;
    samplerCI.minFilter               = VK_FILTER_LINEAR;
    samplerCI.addressModeU            = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    samplerCI.addressModeV            = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    samplerCI.addressModeW            = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    samplerCI.anisotropyEnable        = VK_TRUE;
    samplerCI.maxAnisotropy           = engine->vkData->deviceProperties.limits.maxSamplerAnisotropy;
    samplerCI.borderColor             = VK_BORDER_COLOR_INT_OPAQUE_WHITE;
    samplerCI.unnormalizedCoordinates = VK_FALSE;
    samplerCI.compareEnable           = VK_FALSE;
    samplerCI.compareOp               = VK_COMPARE_OP_ALWAYS;
    samplerCI.mipmapMode              = VK_SAMPLER_MIPMAP_MODE_LINEAR;
    samplerCI.mipLodBias              = 0.0f;
    samplerCI.minLod                  = 0.0f;
    samplerCI.maxLod                  = (f32)engine->vkData->mipLevels;

    VkResult result = vkCreateSampler(engine->vkData->logicalDevice, &samplerCI, 0,
                                      &engine->vkData->textureSampler);
    RV_ASSERT(result == VK_SUCCESS, "failed to create texture sampler!");
}
