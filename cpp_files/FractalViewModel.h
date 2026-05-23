#pragma once
#include "FractalEngineBase.h"
#include <vector>
#include <memory>
#include <string>
#include <vulkan/vulkan.h>
#include "VulkanInternals.h"

class FractalViewModel {
public:
    static FractalViewModel* GetInstance();

    FractalViewModel();
    ~FractalViewModel();

    void InitializeVulkan(VulkanInternals* internals);
    void CleanupVulkan();

    std::vector<std::unique_ptr<FractalEngineBase>>& GetEngines();
    FractalEngineBase* GetSelectedEngine();
    bool IsRendering();
    bool SaveFractalToFile(const std::string& filePath);

    // Getters for shared resources
    VulkanInternals* getVulkanInternals() const { return m_vulkanInternals; }
    VkBuffer getSharedOutputBuffer() const { return m_sharedOutputBuffer; }
    VkDeviceMemory getSharedOutputBufferMemory() const { return m_sharedOutputBufferMemory; }
    size_t getSharedOutputBufferSize() const { return m_sharedOutputBufferSize; }

    void SetSelectedEngine(int index); // Add setter

private:
    void GenerateEngines();

    static FractalViewModel* instance;
    std::vector<std::unique_ptr<FractalEngineBase>> engines;
    int selectedEngineIndex = 0;
    bool isRendering = false;

    // Shared Vulkan Resources
    VulkanInternals* m_vulkanInternals = nullptr;
    VkBuffer m_sharedOutputBuffer = VK_NULL_HANDLE;
    VkDeviceMemory m_sharedOutputBufferMemory = VK_NULL_HANDLE;
    size_t m_sharedOutputBufferSize = 0;

public:
    // Engine properties
    int centerX, centerY, zoom, maxIters, imgX, imgY;
    std::string colorHex;
};