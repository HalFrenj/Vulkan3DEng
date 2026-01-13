#pragma once
#include "VulkanMain/Main/Main.h"
#include "VulkanMain/Main/Load3D/Load3D.h"

#include <string> 
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <tiny_gltf.h>

struct Model;
struct Load3DState;

class ModelLoader
{
public:
    static bool LoadModel3D(const std::string& path, Model& outModel, Load3DState& state);
    static bool LoadGLTFFile(const std::string& path, tinygltf::Model& outGltf);
    static bool ParseMeshes(const tinygltf::Model& gltf, Model& outModel);
    static bool ParseNodes(const tinygltf::Model& gltf, Model& outModel);
    static bool ParseSceneRoot(const tinygltf::Model& gltf, Model& outModel);

    static void ParseNodesRecursive(const tinygltf::Model& gltf, int nodeIdx, glm::mat4 parentMatrix, Model& outModel);

private:
};