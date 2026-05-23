#include "pch.h"
#include "FractalEngines.h"
#include "Utils.h"

using namespace Utils;

void MandelbrotEngine::Render() {
    Logger::LogSection("MandelbrotEngine::Render: Enter");
    Logger::Log("Rendering Mandelbrot with centerX=" + std::to_string(centerX) +
                ", centerY=" + std::to_string(centerY) +
                ", zoom=" + std::to_string(zoom));
    RenderStep(centerX, centerY);
    Logger::LogSection("MandelbrotEngine::Render: Exit");
}

int MandelbrotEngine::RenderStep(int cx, int cy) {
    Logger::Log("MandelbrotEngine::RenderStep: Performing Mandelbrot-specific calculations");
    // Mandelbrot-specific rendering logic here
    return 0; // Example return value
}

void JuliaEngine::Render() {
    Logger::LogSection("JuliaEngine::Render: Enter");
    Logger::Log("Rendering Julia with centerX=" + std::to_string(centerX) +
                ", centerY=" + std::to_string(centerY) +
                ", zoom=" + std::to_string(zoom));
    RenderStep(centerX, centerY);
    Logger::LogSection("JuliaEngine::Render: Exit");
}

int JuliaEngine::RenderStep(int cx, int cy) {
    Logger::Log("JuliaEngine::RenderStep: Performing Julia-specific calculations");
    // Julia-specific rendering logic here
    return 0; // Example return value
}

void BurningShipEngine::Render() {
    Logger::LogSection("BurningShipEngine::Render: Enter");
    Logger::Log("Rendering Burning Ship with centerX=" + std::to_string(centerX) +
                ", centerY=" + std::to_string(centerY) +
                ", zoom=" + std::to_string(zoom));
    RenderStep(centerX, centerY);
    Logger::LogSection("BurningShipEngine::Render: Exit");
}

int BurningShipEngine::RenderStep(int cx, int cy) {
    Logger::Log("BurningShipEngine::RenderStep: Performing Burning Ship-specific calculations");
    // Burning Ship-specific rendering logic here
    return 0; // Example return value
}