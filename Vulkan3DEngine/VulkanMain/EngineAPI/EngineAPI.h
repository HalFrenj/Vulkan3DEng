#pragma once
#include <string>

#include "VulkanMain/Main/Main.h"

struct Model;
struct Load3DState;

class EngineAPI
{
public:
	EngineAPI();
	~EngineAPI();

	void Run();

	bool LoadModel(const std::string& path, Model& outModel);

private:
	bool LoadModelInternal(const std::string& path, Model& outModel);

private:
	VkMain* vk = nullptr;
};