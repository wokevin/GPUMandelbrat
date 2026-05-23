#pragma once
#include "MainWindow.g.h"
#include "cpp_files/VulkanInternals.h"

class FractalViewModel;

namespace winrt::C__MandelbratDrawing::implementation
{
    struct MainWindow : MainWindowT<MainWindow>
    {
        MainWindow();
        ~MainWindow();
        
        void EngineComboBox_SelectionChanged(winrt::Windows::Foundation::IInspectable const& sender, winrt::Microsoft::UI::Xaml::Controls::SelectionChangedEventArgs const& e);
        void RenderButton_Click(winrt::Windows::Foundation::IInspectable const& sender, winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);

    private:
        void InitializeVulkanAndViewModel();
        void PopulateEngineComboBox();
        winrt::Windows::Foundation::IAsyncAction UpdateImageControl();

        FractalViewModel* m_viewModel;
        VulkanInternals m_vulkanInternals;
    };
}

namespace winrt::C__MandelbratDrawing::factory_implementation
{
    struct MainWindow : MainWindowT<MainWindow, implementation::MainWindow>
    {
    };
}
