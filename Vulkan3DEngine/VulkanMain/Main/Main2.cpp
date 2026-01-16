#include "VulkanMain/Main/Main.h"
#include "VulkanMain/VulkanDebug/VulkanDebug.h"

void VkMain::InitWindow() 
{
    glfwInit();

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan", nullptr, nullptr);
}

void VkMain::InitVulkan() 
{
    CreateInstance();
    SetupDebugMessenger();
    CreateSurface();
    PickPhysicalDevice();
    CreateLogicalDevice();
    CreateSwapChain();
    CreateImageViews();
    CreateRenderPass();

    // 1. 레이아웃을 먼저 정의
    CreateDescriptorSetLayout();

    CreateGraphicsPipeline();
    CreateCommandPool(); // 버퍼 생성 시 커맨드가 필요할 수 있으므로 미리 생성

    // 2. 실제 리소스(버퍼) 생성 단계 (중요!)
    // vertex 데이터 초기화는 생성 함수 이전에 하는 것이 안전합니다.
    vertices = {
        {{ 0.0f, -0.5f,  0.0f}, {1.0f, 0.0f, 0.0f}}, // 위쪽 꼭짓점 (빨강)
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}}, // 바닥 1 (초록)
        {{ 0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}}, // 바닥 2 (파랑)
        {{ 0.0f,  0.5f, -0.5f}, {1.0f, 1.0f, 1.0f}}  // 바닥 3 (흰색)
    };

    CreateVertexBuffer();

    // 이 함수가 정의되어 있는지 확인하고 여기서 호출해야 합니다!
    CreateUniformBuffers();

    // 3. 리소스가 다 만들어진 후 디스크립터 연결
    CreateDescriptorPool();
    CreateDescriptorSets();

    CreateFramebuffers();
    CreateSyncObjects();
    CreateCommandBuffer();
}

void VkMain::MainLoop() 
{
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        DrawFrame();
    }

    vkDeviceWaitIdle(device);
}

void VkMain::Cleanup() 
{
    Model model;

    vkDeviceWaitIdle(device);

    // 1️⃣ Uniform Buffers
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        vkUnmapMemory(device, uniformBuffersMemory[i]);
        vkDestroyBuffer(device, uniformBuffers[i], nullptr);
        vkFreeMemory(device, uniformBuffersMemory[i], nullptr);
    }

    // 2️⃣ Descriptor
    vkDestroyDescriptorPool(device, descriptorPool, nullptr);
    vkDestroyDescriptorSetLayout(device, descriptorSetLayout, nullptr);

    // 3️⃣ Vertex / Index Buffers
    for (auto& mesh : model.gpuMeshes) {
        vkDestroyBuffer(device, mesh.vertexBuffer, nullptr);
        vkFreeMemory(device, mesh.vertexMemory, nullptr);
        vkDestroyBuffer(device, mesh.indexBuffer, nullptr);
        vkFreeMemory(device, mesh.indexMemory, nullptr);
    }

    // 4️⃣ Sync Objects
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        vkDestroySemaphore(device, renderFinishedSemaphores[i], nullptr);
        vkDestroySemaphore(device, imageAvailableSemaphore[i], nullptr);
        vkDestroyFence(device, inFlightFence[i], nullptr);
    }

    // 5️⃣ Command Pool
    vkDestroyCommandPool(device, commandPool, nullptr);

    // 6️⃣ Framebuffers
    for (auto framebuffer : swapChainFramebuffers) {
        vkDestroyFramebuffer(device, framebuffer, nullptr);
    }

    // 7️⃣ Pipeline
    vkDestroyPipeline(device, graphicsPipeline, nullptr);
    vkDestroyPipelineLayout(device, pipelineLayout, nullptr);
    vkDestroyRenderPass(device, renderPass, nullptr);

    // 8️⃣ Swapchain
    for (auto imageView : swapChainImageViews) {
        vkDestroyImageView(device, imageView, nullptr);
    }
    vkDestroySwapchainKHR(device, swapChain, nullptr);

    // 9️⃣ Device
    vkDestroyDevice(device, nullptr);
    vkDestroySurfaceKHR(instance, surface, nullptr);

    // 🔟 Instance 계층
    if (VkDebug::enableValidationLayers) {
        VkDebug::DestroyDebugUtilsMessengerEXT(instance, debugMessenger, nullptr);
    }
    vkDestroyInstance(instance, nullptr);

    glfwDestroyWindow(window);
    glfwTerminate();
}