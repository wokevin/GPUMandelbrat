#pragma once

#include <vulkan/vulkan.h>
#include <string>
#include <vector>

// Push constant structures matching the shaders
struct MandelbrotPushConstants {
    double Xa;
    double Ya;
    double Zoom;
    int MaxIters;
    int ImgX;
    int ImgY;
    uint32_t ColorR;
    uint32_t ColorG;
    uint32_t ColorB;
    uint32_t pad1, pad2; // Padding for std430 alignment
};

struct JuliaPushConstants {
    float Xa;
    float Ya;
    float Xb;
    float Yb;
    float CjReal;
    float CjImag;
    int MaxIters;
    int ImgX;
    int ImgY;
    uint32_t ColorR;
    uint32_t ColorG;
    uint32_t ColorB;
};

struct BurningShipPushConstants {
    double Xa;
    double Ya;
    double Zoom;
    int MaxIters;
    int ImgX;
    int ImgY;
    uint32_t ColorR;
    uint32_t ColorG;
    uint32_t ColorB;
    uint32_t pad1, pad2; // Padding for std430 alignment
};

class VulkanInternals {
public:
    void Initialize(VkDevice device, VkPhysicalDevice physicalDevice, VkCommandPool commandPool, VkQueue computeQueue);
    void Cleanup();

    void DispatchCompute(
        const std::string& shaderPath,
        void* pushConstants,
        uint32_t pushConstantsSize,
        VkBuffer outputBuffer,
        uint32_t groupCountX,
        uint32_t groupCountY,
        uint32_t groupCountZ
    );

    VkDevice getDevice() const { return m_device; }
    VkPhysicalDevice getPhysicalDevice() const { return m_physicalDevice; }

    static uint32_t findMemoryType(VkPhysicalDevice physicalDevice, uint32_t typeFilter, VkMemoryPropertyFlags properties);

private:
    VkDevice m_device = VK_NULL_HANDLE;
    VkPhysicalDevice m_physicalDevice = VK_NULL_HANDLE;
    VkCommandPool m_commandPool = VK_NULL_HANDLE;
    VkQueue m_computeQueue = VK_NULL_HANDLE;

    VkShaderModule createShaderModule(const std::vector<char>& code);
};
