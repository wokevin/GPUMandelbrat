#include "pch.h"
#include "FractalViewModel.h"
#include "Utils.h"
#include "FractalEngines.h"
#include "FractalGPUEngines.h"
#include <stdexcept>

using namespace Utils;

FractalViewModel* FractalViewModel::instance = nullptr;

FractalViewModel* FractalViewModel::GetInstance() {
    if (!instance) {
        instance = new FractalViewModel();
    }
    return instance;
}

FractalViewModel::FractalViewModel() {
    Logger::LogSection("FractalViewModel::FractalViewModel: Enter");
    centerX = 0;
    centerY = 0;
    zoom = 5;
    maxIters = 10000;
    imgX = 1900;
    imgY = 1080;
    colorHex = "#7851a9";
    Logger::LogSection("FractalViewModel::FractalViewModel: Exit");
}

FractalViewModel::~FractalViewModel() {
    CleanupVulkan();
}

void FractalViewModel::InitializeVulkan(VulkanInternals* internals) {
    m_vulkanInternals = internals;
    if (!m_vulkanInternals) return;

    size_t bufferSize = imgX * imgY * sizeof(uint32_t);
    VkDevice device = m_vulkanInternals->getDevice();

    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = bufferSize;
    bufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateBuffer(device, &bufferInfo, nullptr, &m_sharedOutputBuffer) != VK_SUCCESS) {
        throw std::runtime_error("failed to create shared output buffer!");
    }

    VkMemoryRequirements memRequirements;
    vkGetBufferMemoryRequirements(device, m_sharedOutputBuffer, &memRequirements);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memRequirements.size;
    allocInfo.memoryTypeIndex = VulkanInternals::findMemoryType(
        m_vulkanInternals->getPhysicalDevice(),
        memRequirements.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
    );

    if (vkAllocateMemory(device, &allocInfo, nullptr, &m_sharedOutputBufferMemory) != VK_SUCCESS) {
        throw std::runtime_error("failed to allocate shared buffer memory!");
    }

    vkBindBufferMemory(device, m_sharedOutputBuffer, m_sharedOutputBufferMemory, 0);

    // Now that Vulkan is initialized, generate the engines
    GenerateEngines();
}

void FractalViewModel::CleanupVulkan() {
    if (m_vulkanInternals && m_vulkanInternals->getDevice()) {
        VkDevice device = m_vulkanInternals->getDevice();
        if (m_sharedOutputBuffer != VK_NULL_HANDLE) {
            vkDestroyBuffer(device, m_sharedOutputBuffer, nullptr);
        }
        if (m_sharedOutputBufferMemory != VK_NULL_HANDLE) {
            vkFreeMemory(device, m_sharedOutputBufferMemory, nullptr);
        }
    }
}

void FractalViewModel::GenerateEngines() {
    Logger::LogSection("FractalViewModel::GenerateEngines: Enter");
    engines.clear();

    engines.push_back(std::make_unique<MandelbrotEngine>());
    engines.push_back(std::make_unique<JuliaEngine>());
    engines.push_back(std::make_unique<BurningShipEngine>());

    if (m_vulkanInternals) {
        engines.push_back(std::make_unique<MandelbrotGpuEngine>(this));
        engines.push_back(std::make_unique<JuliaGpuEngine>(this));
        engines.push_back(std::make_unique<BurningShipGpuEngine>(this));
    }

    Logger::Log("FractalViewModel::GenerateEngines: Engines generated");
}

std::vector<std::unique_ptr<FractalEngineBase>>& FractalViewModel::GetEngines() {
    return engines;
}

FractalEngineBase* FractalViewModel::GetSelectedEngine() {
    if (selectedEngineIndex < 0 || selectedEngineIndex >= engines.size()) {
        return nullptr;
    }
    return engines[selectedEngineIndex].get();
}

void FractalViewModel::SetSelectedEngine(int index) {
    if (index >= 0 && index < static_cast<int>(engines.size())) {
        selectedEngineIndex = index;
    }
}

bool FractalViewModel::IsRendering() {
    return isRendering;
}

bool FractalViewModel::SaveFractalToFile(const std::string& filePath) {
    Logger::Log("FractalViewModel::SaveFractalToFile: Saving fractal to " + filePath);
    return true;
}