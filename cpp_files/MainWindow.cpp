#include "pch.h"
#include "MainWindow.h"
#include "Utils.h"
#include "FractalViewModel.h"
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <chrono>

using namespace Utils; // Added to fix Logger namespace issues

MainWindow::MainWindow() {
    Logger::LogSection("MainWindow::MainWindow: Enter");

    // Initialize ViewModel
    viewModel = FractalViewModel::GetInstance();
    Logger::Log("MainWindow::MainWindow: ViewModel initialized");

    // Initialize engines
    InitializeEngines();

    Logger::LogSection("MainWindow::MainWindow: Exit");
}

void MainWindow::InitializeEngines() {
    Logger::LogSection("MainWindow::InitializeEngines: Enter");

    engineList.push_back("No Engine Selected");
    for (const auto& engine : viewModel->GetEngines()) {
        engineList.push_back(engine->GetName());
    }

    Logger::Log("MainWindow::InitializeEngines: Engine list initialized");
    Logger::LogSection("MainWindow::InitializeEngines: Exit");
}

void MainWindow::RenderButton_Click() {
    Logger::LogSection("MainWindow::RenderButton_Click: Enter");

    if (viewModel->IsRendering()) {
        Logger::Log("MainWindow::RenderButton_Click: Already rendering, ignoring click");
        Logger::LogSection("MainWindow::RenderButton_Click: Exit");
        return;
    }

    auto selectedEngine = viewModel->GetSelectedEngine();
    if (!selectedEngine) {
        Logger::LogError("MainWindow::RenderButton_Click: No engine selected");
        Logger::LogSection("MainWindow::RenderButton_Click: Exit");
        return;
    }

    Logger::Log("MainWindow::RenderButton_Click: Starting render with engine: " + selectedEngine->GetName());

    auto start = std::chrono::high_resolution_clock::now();
    try {
        selectedEngine->Render();
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        Logger::Log("MainWindow::RenderButton_Click: Render completed in " + std::to_string(duration) + " ms");
    } catch (const std::exception& ex) {
        Logger::LogError("MainWindow::RenderButton_Click: Render failed: " + std::string(ex.what()));
    }

    Logger::LogSection("MainWindow::RenderButton_Click: Exit");
}

void MainWindow::SaveAsMenuItem_Click() {
    Logger::LogSection("MainWindow::SaveAsMenuItem_Click: Enter");

    if (viewModel->GetSelectedEngine() == nullptr) {
        Logger::LogError("MainWindow::SaveAsMenuItem_Click: No engine selected or no fractal to save");
        Logger::LogSection("MainWindow::SaveAsMenuItem_Click: Exit");
        return;
    }

    std::string filePath = "GeneratedFractal.png"; // Example path
    if (viewModel->SaveFractalToFile(filePath)) {
        Logger::Log("MainWindow::SaveAsMenuItem_Click: Fractal saved to " + filePath);
    } else {
        Logger::LogError("MainWindow::SaveAsMenuItem_Click: Failed to save fractal");
    }

    Logger::LogSection("MainWindow::SaveAsMenuItem_Click: Exit");
}