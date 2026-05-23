#ifndef VULKAN_CONTEXT_H
#define VULKAN_CONTEXT_H

#include <vulkan/vulkan.h>
#include <string>

class VulkanContext {
public:
    VulkanContext();
    ~VulkanContext();

    void initialize();
    VkPipeline createComputePipeline(VkShaderModule shaderModule, const std::string& entryName);
    VkShaderModule createShaderModule(const std::string& filePath);

private:
    VkInstance instance;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device;
    VkQueue computeQueue;
    VkCommandPool commandPool;
    VkDescriptorSetLayout descriptorSetLayout;
    VkPipelineLayout pipelineLayout;
    VkDescriptorPool descriptorPool;

    void createInstance();
    void selectPhysicalDevice();
    void createLogicalDevice();
    void createCommandPool();
    void createDescriptorSetLayout();
    void createPipelineLayout();
    void createDescriptorPool();
    void cleanup();
};

#endif // VULKAN_CONTEXT_H