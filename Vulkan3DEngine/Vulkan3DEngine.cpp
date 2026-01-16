// Vulkan3DEngine.cpp : 애플리케이션의 진입점을 정의합니다.
//
#include "VulkanMain/Main/Main.h"
#include "VulkanMain/Main/Load3D/Load3D.h"
#include "VulkanMain/EngineAPI/EngineAPI.h"

using namespace std;

int main()
{
	/*
	Model model;
	ModelLoader modelloader;
	Load3DState loadState{};

	if (!modelloader.LoadModel3D(
		"C:/Users/kym10/Desktop/gltf_logo/scene.gltf",
		model, 
		loadState
	)) {
		return -1;
	}

	VkMain vkm;
	vkm.init();                    // 🔥device 생성
	vkm.UploadModelToGPU(model);   //  buffer 생성 (device 살아있음)
	vkm.SetModel(&model);          //  모델 연결
	vkm.mainLoop();                // 렌더 루프
	vkm.shutdown();				//  device 파괴
	*/			



	return 0;
}
