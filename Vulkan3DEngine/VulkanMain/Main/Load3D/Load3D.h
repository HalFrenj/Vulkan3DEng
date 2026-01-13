#pragma once
#include "VulkanMain/Main/Main.h"
#include "VulkanMain/Vertex/UBO/Ubo.h"
#include "VulkanMain/Vertex/Vertex.h"
#include "VulkanMain/Main/Load3D/ModelLoader.h"

struct Load3DState 
{
    bool fileLoaded = false;
    bool meshParsed = false;
    bool nodeParsed = false;
    bool transformParsed = false;
};

struct MeshPrimitive 
{
    std::vector<Vertex>   vertices;
    std::vector<uint32_t> indices;
    uint32_t materialIndex = UINT32_MAX;
};

struct Mesh 
{
    std::vector<MeshPrimitive> primitives;
};

struct GPUMesh
{
    VkBuffer vertexBuffer;
    VkDeviceMemory vertexMemory;
    VkBuffer indexBuffer;
    VkDeviceMemory indexMemory;

    uint32_t indexCount;
    uint32_t meshIndex;
    uint32_t primitiveIndex;
};

struct Transform 
{
    glm::vec3 position;
    glm::quat rotation;
    glm::vec3 scale;
};

struct Node
{
    int32_t meshIndex = -1;              // 연결된 Mesh 인덱스 (-1이면 없음)
    Transform transform;                 // 로컬 변환 (TRS)
    glm::mat4 worldMatrix{ 1.0f };       // 부모 포함 최종 행렬
    std::vector<int32_t> children;       // 자식 노드 인덱스
};

struct Model
{
    std::vector<Mesh> cpuMeshes;
    std::vector<GPUMesh> gpuMeshes;
    std::vector<Node> nodes;
    int32_t rootNode = -1;

    void Clear()
    {
        cpuMeshes.clear();
        gpuMeshes.clear();
        nodes.clear();
        rootNode = -1;
    }
};