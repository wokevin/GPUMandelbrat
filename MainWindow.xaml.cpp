#include "pch.h"
#include "MainWindow.xaml.h"
#if __has_include("MainWindow.g.cpp")
#include "MainWindow.g.cpp"
#endif

// Corrected Include Paths
#include "cpp_files/FractalViewModel.h"
#include "cpp_files/VulkanInternals.h"

#include <stdexcept>
#include <vector>

// WinRT headers specific to this file's implementation
#include "winrt/Microsoft.UI.Xaml.Media.Imaging.h"
#include "winrt/Windows.Graphics.Imaging.h"
#include <robuffer.h>

using namespace winrt;
using namespace Microsoft::UI::Xaml;

struct __declspec(uuid("905a0fef-bc53-11df-8c49-001e4fc686da")) IMemoryBufferByteAccess : ::IUnknown
{
    virtual HRESULT __stdcall GetBuffer(uint8_t** value, uint32_t* capacity) = 0;
};

// Placeholder for Vulkan setup (remains the same)
void InitializeVulkanPlaceholder(VulkanInternals& internals)
{
    VkApplicationInfo appInfo{ VK_STRUCTURE_TYPE_APPLICATION_INFO };
    appInfo.pApplicationName = "FractalRenderer";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "No Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_0;

    VkInstanceCreateInfo createInfo{ VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO };
    createInfo.pApplicationInfo = &appInfo;
    VkInstance instance;
    if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS) {
        throw std::runtime_error("failed to create instance!");
    }

    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
    if (deviceCount == 0) throw std::runtime_error("failed to find GPUs with Vulkan support!");
    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());
    VkPhysicalDevice physicalDevice = devices[0];

    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, nullptr);
    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, queueFamilies.data());
    uint32_t computeFamilyIndex = 0;
    for (uint32_t i = 0; i < queueFamilies.size(); i++) {
        if (queueFamilies[i].queueFlags & VK_QUEUE_COMPUTE_BIT) {
            computeFamilyIndex = i;
            break;
        }
    }

    float queuePriority = 1.0f;
    VkDeviceQueueCreateInfo queueCreateInfo{ VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO };
    queueCreateInfo.queueFamilyIndex = computeFamilyIndex;
    queueCreateInfo.queueCount = 1;
    queueCreateInfo.pQueuePriorities = &queuePriority;

    VkDeviceCreateInfo deviceCreateInfo{ VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO };
    deviceCreateInfo.pQueueCreateInfos = &queueCreateInfo;
    deviceCreateInfo.queueCreateInfoCount = 1;
    VkDevice device;
    if (vkCreateDevice(physicalDevice, &deviceCreateInfo, nullptr, &device) != VK_SUCCESS) {
        throw std::runtime_error("failed to create logical device!");
    }
    VkQueue computeQueue;
    vkGetDeviceQueue(device, computeFamilyIndex, 0, &computeQueue);

    VkCommandPoolCreateInfo poolInfo{ VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO };
    poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    poolInfo.queueFamilyIndex = computeFamilyIndex;
    VkCommandPool commandPool;
    if (vkCreateCommandPool(device, &poolInfo, nullptr, &commandPool) != VK_SUCCESS) {
        throw std::runtime_error("failed to create command pool!");
    }

    internals.Initialize(device, physicalDevice, commandPool, computeQueue);
}


namespace winrt::C__MandelbratDrawing::implementation
{
    MainWindow::MainWindow()
    {
        InitializeComponent();
        InitializeVulkanAndViewModel();
        PopulateEngineComboBox();
    }

    MainWindow::~MainWindow()
    {
        if (m_viewModel) {
            m_viewModel->CleanupVulkan();
        }
    }

    void MainWindow::InitializeVulkanAndViewModel()
    {
        InitializeVulkanPlaceholder(m_vulkanInternals);
        m_viewModel = FractalViewModel::GetInstance();
        m_viewModel->InitializeVulkan(&m_vulkanInternals);
    }

    void MainWindow::PopulateEngineComboBox()
    {
        for (const auto& engine : m_viewModel->GetEngines())
        {
            EngineComboBox().Items().Append(winrt::box_value(winrt::to_hstring(engine->GetName())));
        }
        EngineComboBox().SelectedIndex(0);
        m_viewModel->SetSelectedEngine(0);
    }

    void MainWindow::EngineComboBox_SelectionChanged(Windows::Foundation::IInspectable const&, Controls::SelectionChangedEventArgs const&)
    {
        m_viewModel->SetSelectedEngine(EngineComboBox().SelectedIndex());
    }

    void MainWindow::RenderButton_Click(Windows::Foundation::IInspectable const&, RoutedEventArgs const&)
    {
        auto selectedEngine = m_viewModel->GetSelectedEngine();
        if (selectedEngine)
        {
            selectedEngine->Render();
            UpdateImageControl();
        }
    }

    Windows::Foundation::IAsyncAction MainWindow::UpdateImageControl()
    {
        co_await winrt::resume_background();

        auto device = m_vulkanInternals.getDevice();
        auto memory = m_viewModel->getSharedOutputBufferMemory();
        auto bufferSize = m_viewModel->getSharedOutputBufferSize();
        int imageWidth = m_viewModel->imgX;
        int imageHeight = m_viewModel->imgY;

        void* mappedMemory = nullptr;
        vkMapMemory(device, memory, 0, bufferSize, 0, &mappedMemory);

        Windows::Graphics::Imaging::SoftwareBitmap softwareBitmap(
            Windows::Graphics::Imaging::BitmapPixelFormat::Bgra8,
            imageWidth,
            imageHeight,
            Windows::Graphics::Imaging::BitmapAlphaMode::Premultiplied);
        {
            Windows::Graphics::Imaging::BitmapBuffer bitmapBuffer = softwareBitmap.LockBuffer(Windows::Graphics::Imaging::BitmapBufferAccessMode::Write);
            Windows::Foundation::IMemoryBufferReference reference = bitmapBuffer.CreateReference();
            
            auto byteAccess = reference.as<IMemoryBufferByteAccess>();
            uint8_t* dataInBytes;
            uint32_t capacity;
            byteAccess->GetBuffer(&dataInBytes, &capacity);
            memcpy(dataInBytes, mappedMemory, (size_t)bufferSize);
        }

        vkUnmapMemory(device, memory);

        // This will now compile correctly because pch.h provides the necessary definitions.
        co_await resume_foreground(this->DispatcherQueue());

        Media::Imaging::SoftwareBitmapSource source;
        co_await source.SetBitmapAsync(softwareBitmap);
        FractalImage().Source(source);
    }
}
