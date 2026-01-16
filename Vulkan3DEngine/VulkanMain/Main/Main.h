#pragma once
#define GLM_ENABLE_EXPERIMENTAL
#define GLFW_INCLUDE_VULKAN
#include "VulkanMain/Vertex/Vertex.h"
#include "VulkanMain/Main/Load3D/Load3D.h"

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vulkan/vulkan.h>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/matrix_decompose.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <tiny_gltf.h>

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <array>
#include <cassert>

struct Model;

class VkMain {
public:
    void init()
    {
        InitWindow();
        InitVulkan();
    }

    void mainLoop()
    {
        MainLoop();
    }

    void shutdown()
    {
        Cleanup();
    }

    // 기존 run은 유지 (선택)
    void run()
    {
        init();
        mainLoop();
        shutdown();
    }

    void SetModel(Model* model);

    void CreateBuffer(
        VkDeviceSize size, 
        VkBufferUsageFlags usage, 
        VkMemoryPropertyFlags properties, 
        VkBuffer& buffer, 
        VkDeviceMemory& bufferMemory
    );

    void CopyBuffer(VkBuffer src, VkBuffer dst, VkDeviceSize size);
    void DestroyModelGPU(Model& model);
    void RenderModel(VkCommandBuffer cmd, const Model& model);

    bool UploadModelToGPU(Model& model);

    uint32_t FindMemoryType(
        VkPhysicalDevice physicalDevice, 
        uint32_t typeFilter, 
        VkMemoryPropertyFlags properties
    );

private:
    void InitWindow();
    void InitVulkan();
    void MainLoop();
    void Cleanup();

    void CreateInstance();
    void SetupDebugMessenger();
    void CreateSurface();
    void PickPhysicalDevice();
    void CreateLogicalDevice();
    void CreateSwapChain();
    void CreateImageViews();
    void CreateRenderPass();
    void CreateGraphicsPipeline();
    void CreateDescriptorPool();
    void CreateDescriptorSetLayout();
    void CreateDescriptorSets();
    void CreateFramebuffers();
    void CreateCommandPool();
    void CreateCommandBuffer();
    void RecordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);
    void CreateVertexBuffer();
	void CreateUniformBuffers();
    void CreateSyncObjects();
	void UpdateUniformBuffer(uint32_t currentImage);
	void DrawFrame();

    GLFWwindow* window;

    VkInstance instance;
    VkDebugUtilsMessengerEXT debugMessenger;
    VkSurfaceKHR surface;

    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device;

    VkQueue graphicsQueue;
    VkQueue presentQueue;

    VkSwapchainKHR swapChain;
    std::vector<VkImage> swapChainImages;
    VkFormat swapChainImageFormat;
    VkExtent2D swapChainExtent;
    std::vector<VkImageView> swapChainImageViews;
    std::vector<VkFramebuffer> swapChainFramebuffers;

    VkRenderPass renderPass;
    VkPipelineLayout pipelineLayout;
    VkPipeline graphicsPipeline;

    VkCommandPool commandPool;
    std::vector<VkCommandBuffer> commandBuffer;

    std::vector<VkSemaphore> imageAvailableSemaphore;
    std::vector<VkSemaphore> renderFinishedSemaphores;
    std::vector<VkFence> inFlightFence;
    std::vector<VkFence> imagesInFlight;

    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    std::vector<Vertex> vertices;

    int width = 0;
	int height = 0;

    const uint32_t WIDTH = 800;
    const uint32_t HEIGHT = 600;

    uint32_t imageCount = 0;
    uint32_t currentFrame = 0;
    uint32_t imageIndex;

    const int MAX_FRAMES_IN_FLIGHT = 2;

    // === Descriptor ===
    VkDescriptorPool descriptorPool = VK_NULL_HANDLE;
    VkDescriptorSetLayout descriptorSetLayout = VK_NULL_HANDLE;

    std::vector<VkDescriptorSet> descriptorSets;

	// === Uniform Buffers UBO is already defined in Vertex.h ===
    std::vector<VkBuffer> uniformBuffers;
    std::vector<VkDeviceMemory> uniformBuffersMemory;
    std::vector<void*> uniformBuffersMapped;

    Model* loadedModel = nullptr;
};