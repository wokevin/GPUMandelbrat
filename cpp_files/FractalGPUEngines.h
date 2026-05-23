# pragma once
#include "FractalEngineBase.h"
#include <vulkan/vulkan.h>

class FractalViewModel; // Forward declaration

class FractalGpuEngineBase : public FractalEngineBase {
public:
    FractalGpuEngineBase(FractalViewModel* viewModel);
    virtual ~FractalGpuEngineBase();

    void Render() override;
    int RenderStep(int cx, int cy) override;

protected:
    virtual void RenderOnGpu() = 0;
    virtual void createPipeline() = 0;
    void cleanupPipeline();

    FractalViewModel* m_viewModel;

    // Engine-specific resources
    VkPipeline m_pipeline = VK_NULL_HANDLE;
    VkPipelineLayout m_pipelineLayout = VK_NULL_HANDLE;
};

class MandelbrotGpuEngine : public FractalGpuEngineBase {
public:
    MandelbrotGpuEngine(FractalViewModel* viewModel);
protected:
    void RenderOnGpu() override;
    void createPipeline() override;
};

class JuliaGpuEngine : public FractalGpuEngineBase {
public:
    JuliaGpuEngine(FractalViewModel* viewModel);
protected:
    void RenderOnGpu() override;
    void createPipeline() override;
};

class BurningShipGpuEngine : public FractalGpuEngineBase {
public:
    BurningShipGpuEngine(FractalViewModel* viewModel);
protected:
    void RenderOnGpu() override;
    void createPipeline() override;
};