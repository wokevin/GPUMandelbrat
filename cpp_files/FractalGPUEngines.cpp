#include "pch.h"
#include "FractalGPUEngines.h"
#include "FractalViewModel.h"
#include "VulkanInternals.h"
#include <vulkan/vulkan.h> // Add Vulkan header
#include "Utils.h"
#include <stdexcept>
#include <sstream>
#include <iomanip>

using namespace Utils;

// Helper to parse hex color string
void parseColor(const std::string& hex, uint32_t& r, uint32_t& g, uint32_t& b) {
    std::string cleanHex = (hex[0] == '#') ? hex.substr(1) : hex;
    if (cleanHex.length() != 6) {
        r = g = b = 0;
        return;
    }
    unsigned int colorVal;
    std::stringstream ss;
    ss << std::hex << cleanHex;
    ss >> colorVal;
    r = (colorVal >> 16) & 0xFF;
    g = (colorVal >> 8) & 0xFF;
    b = colorVal & 0xFF;
}

// --- FractalGpuEngineBase ---
FractalGpuEngineBase::FractalGpuEngineBase(FractalViewModel* viewModel) : m_viewModel(viewModel) {}

FractalGpuEngineBase::~FractalGpuEngineBase() {
    cleanupPipeline();
}

void FractalGpuEngineBase::Render() {
    RenderOnGpu();
}

int FractalGpuEngineBase::RenderStep(int cx, int cy) {
    return 0; // Not used for GPU engines
}

void FractalGpuEngineBase::cleanupPipeline() {
    if (m_pipeline != VK_NULL_HANDLE) {
        vkDestroyPipeline(m_viewModel->getVulkanInternals()->getDevice(), m_pipeline, nullptr);
        m_pipeline = VK_NULL_HANDLE;
    }
    if (m_pipelineLayout != VK_NULL_HANDLE) {
        vkDestroyPipelineLayout(m_viewModel->getVulkanInternals()->getDevice(), m_pipelineLayout, nullptr);
        m_pipelineLayout = VK_NULL_HANDLE;
    }
}

// --- MandelbrotGpuEngine ---
MandelbrotGpuEngine::MandelbrotGpuEngine(FractalViewModel* viewModel) : FractalGpuEngineBase(viewModel) {
    name = "Mandelbrot GPU Engine";
}

void MandelbrotGpuEngine::createPipeline() {
    // Implementation to create and cache the pipeline for Mandelbrot
}

void MandelbrotGpuEngine::RenderOnGpu() {
    if (!m_viewModel || !m_viewModel->getVulkanInternals()) return;
    // if (m_pipeline == VK_NULL_HANDLE) createPipeline(); // To be implemented

    Logger::Log("MandelbrotGpuEngine::RenderOnGpu: Rendering Mandelbrot on GPU");

    MandelbrotPushConstants constants{};
    constants.Xa = m_viewModel->centerX;
    constants.Ya = m_viewModel->centerY;
    constants.Zoom = m_viewModel->zoom;
    constants.MaxIters = m_viewModel->maxIters;
    constants.ImgX = m_viewModel->imgX;
    constants.ImgY = m_viewModel->imgY;
    parseColor(m_viewModel->colorHex, constants.ColorR, constants.ColorG, constants.ColorB);

    uint32_t groupCountX = (m_viewModel->imgX + 15) / 16;
    uint32_t groupCountY = (m_viewModel->imgY + 15) / 16;

    m_viewModel->getVulkanInternals()->DispatchCompute(
        "shaders/mandelbrot.spv",
        &constants,
        sizeof(MandelbrotPushConstants),
        m_viewModel->getSharedOutputBuffer(),
        groupCountX,
        groupCountY,
        1
    );
}

// --- JuliaGpuEngine ---
JuliaGpuEngine::JuliaGpuEngine(FractalViewModel* viewModel) : FractalGpuEngineBase(viewModel) {
    name = "Julia GPU Engine";
}

void JuliaGpuEngine::createPipeline() {
    // Implementation to create and cache the pipeline for Julia
}

void JuliaGpuEngine::RenderOnGpu() {
    if (!m_viewModel || !m_viewModel->getVulkanInternals()) return;
    // if (m_pipeline == VK_NULL_HANDLE) createPipeline(); // To be implemented

    Logger::Log("JuliaGpuEngine::RenderOnGpu: Rendering Julia on GPU");

    JuliaPushConstants constants{};
    constants.Xa = -2.0f;
    constants.Ya = -2.0f;
    constants.Xb = 2.0f;
    constants.Yb = 2.0f;
    constants.CjReal = -0.8f;
    constants.CjImag = 0.156f;
    constants.MaxIters = m_viewModel->maxIters;
    constants.ImgX = m_viewModel->imgX;
    constants.ImgY = m_viewModel->imgY;
    parseColor(m_viewModel->colorHex, constants.ColorR, constants.ColorG, constants.ColorB);

    uint32_t groupCountX = (m_viewModel->imgX + 15) / 16;
    uint32_t groupCountY = (m_viewModel->imgY + 15) / 16;

    m_viewModel->getVulkanInternals()->DispatchCompute(
        "shaders/julia.spv",
        &constants,
        sizeof(JuliaPushConstants),
        m_viewModel->getSharedOutputBuffer(),
        groupCountX,
        groupCountY,
        1
    );
}

// --- BurningShipGpuEngine ---
BurningShipGpuEngine::BurningShipGpuEngine(FractalViewModel* viewModel) : FractalGpuEngineBase(viewModel) {
    name = "Burning Ship GPU Engine";
}

void BurningShipGpuEngine::createPipeline() {
    // Implementation to create and cache the pipeline for Burning Ship
}

void BurningShipGpuEngine::RenderOnGpu() {
    if (!m_viewModel || !m_viewModel->getVulkanInternals()) return;
    // if (m_pipeline == VK_NULL_HANDLE) createPipeline(); // To be implemented

    Logger::Log("BurningShipGpuEngine::RenderOnGpu: Rendering Burning Ship on GPU");

    BurningShipPushConstants constants{};
    constants.Xa = m_viewModel->centerX;
    constants.Ya = m_viewModel->centerY;
    constants.Zoom = m_viewModel->zoom;
    constants.MaxIters = m_viewModel->maxIters;
    constants.ImgX = m_viewModel->imgX;
    constants.ImgY = m_viewModel->imgY;
    parseColor(m_viewModel->colorHex, constants.ColorR, constants.ColorG, constants.ColorB);

    uint32_t groupCountX = (m_viewModel->imgX + 15) / 16;
    uint32_t groupCountY = (m_viewModel->imgY + 15) / 16;

    m_viewModel->getVulkanInternals()->DispatchCompute(
        "shaders/BurningShip.spv",
        &constants,
        sizeof(BurningShipPushConstants),
        m_viewModel->getSharedOutputBuffer(),
        groupCountX,
        groupCountY,
        1
    );
}