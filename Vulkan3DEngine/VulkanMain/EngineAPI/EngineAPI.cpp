#include "VulkanMain/EngineAPI/EngineAPI.h"

#include <iostream>
#include <stdexcept>

// Engine 내부 의존성
#include "VulkanMain/Main/Main.h"
#include "VulkanMain/Main/Load3D/Load3D.h"
#include "VulkanMain/Main/Load3D/ModelLoader.h"

EngineAPI::EngineAPI()
{
	// VkMain은 엔진 내부에서만 소유
	vk = new VkMain();
}

EngineAPI::~EngineAPI()
{
	// GPU 리소스 정리는 VkMain 내부에서 수행
	delete vk;
	vk = nullptr;
}

void EngineAPI::Run()
{
	if (!vk) {
		throw std::runtime_error("Engine::Run() - VkMain is null");
	}

	vk->run();
}

bool EngineAPI::LoadModel(const std::string& path, Model& outModel)
{
	if (!vk) {
		std::cerr << "[Engine] VkMain not initialized\n";
		return false;
	}

	return LoadModelInternal(path, outModel);
}

bool EngineAPI::LoadModelInternal(const std::string& path, Model& outModel)
{
    Load3DState state;

    // --------------------------------------------------
    // 1️⃣ CPU 로딩 (파일 → 메모리)
    // --------------------------------------------------
    if (!ModelLoader::LoadModel3D(path, outModel, state))
    {
        std::cerr << "[Engine] Failed to load model file: "
            << path << std::endl;
        return false;
    }

    if (!state.fileLoaded || !state.meshParsed)
    {
        std::cerr << "[Engine] Model loading incomplete: "
            << path << std::endl;
        return false;
    }

    // --------------------------------------------------
    // 2️⃣ GPU 업로드 (메모리 → Vulkan 리소스)
    // --------------------------------------------------
    if (!vk->UploadModelToGPU(outModel))
    {
        std::cerr << "[Engine] Failed to upload model to GPU: "
            << path << std::endl;
        return false;
    }

    std::cout << "[Engine] Model loaded successfully: "
        << path << std::endl;

    return true;
}