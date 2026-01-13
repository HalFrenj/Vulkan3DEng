#include "VulkanMain/Main/Load3D/Load3D.h"
#include "VulkanMain/Main/Load3D/ModelLoader.h"
#include "VulkanMain/Main/Main.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// 1. 메인 로드 함수: 모든 과정을 순차적으로 실행
bool ModelLoader::LoadModel3D(const std::string& path, Model& outModel, Load3DState& state)
{
    // 상태 초기화 (매우 중요)
    state = {};
    outModel.Clear();   // 기존 데이터 제거 (선택이지만 강력 추천)

    tinygltf::Model gltf;

    // 1. 파일 로드
    if (!LoadGLTFFile(path, gltf)) {
        state.fileLoaded = false;
        return false;
    }
    state.fileLoaded = true;

    // 2. 메쉬 파싱 (CPU Mesh)
    if (!ParseMeshes(gltf, outModel)) {
        state.meshParsed = false;
        return false;
    }
    state.meshParsed = true;

    // 3. 노드 파싱 (계층 정보)
    if (!ParseNodes(gltf, outModel)) {
        state.nodeParsed = false;
        return false;
    }
    state.nodeParsed = true;

    // 4. 씬 루트 & 트랜스폼 계산
    if (!ParseSceneRoot(gltf, outModel)) {
        state.transformParsed = false;
        return false;
    }
    state.transformParsed = true;

    return true;
}

// 2. tinygltf를 이용한 파일 읽기
bool ModelLoader::LoadGLTFFile(const std::string& path, tinygltf::Model& outGltf)
{
    tinygltf::TinyGLTF loader;
    std::string err, warn;

    bool isBinary = (path.substr(path.find_last_of(".") + 1) == "glb");
    bool ret = isBinary ?
        loader.LoadBinaryFromFile(&outGltf, &err, &warn, path) :
        loader.LoadASCIIFromFile(&outGltf, &err, &warn, path);

    if (!warn.empty()) std::cout << "glTF Warn: " << warn << std::endl;
    if (!err.empty()) std::cerr << "glTF Err: " << err << std::endl;

    return ret;
}

// 3. 메쉬 데이터 추출 (정점, 인덱스, 재질 번호)
bool ModelLoader::ParseMeshes(const tinygltf::Model& gltf, Model& outModel)
{
    for (const auto& gltfMesh : gltf.meshes) {
        Mesh engineMesh;
        for (const auto& primitive : gltfMesh.primitives) {
            MeshPrimitive enginePrim;
            enginePrim.materialIndex = primitive.material;

            // Position 데이터 접근
            const auto& posAccessor = gltf.accessors[primitive.attributes.at("POSITION")];
            const auto& posView = gltf.bufferViews[posAccessor.bufferView];
            const float* posData = reinterpret_cast<const float*>(&gltf.buffers[posView.buffer].data[posAccessor.byteOffset + posView.byteOffset]);

            for (size_t i = 0; i < posAccessor.count; ++i) {
                Vertex v{};
                v.pos = glm::make_vec3(&posData[i * 3]);
                v.color = glm::vec3(1.0f); // 기본값
                enginePrim.vertices.push_back(v);
            }

            // Index 데이터 접근
            if (primitive.indices >= 0) {
                const auto& idxAccessor = gltf.accessors[primitive.indices];
                const auto& idxView = gltf.bufferViews[idxAccessor.bufferView];
                const auto& idxBuffer = gltf.buffers[idxView.buffer];

                const uint8_t* basePtr =
                    idxBuffer.data.data() +
                    idxView.byteOffset +
                    idxAccessor.byteOffset;

                size_t stride =
                    idxView.byteStride != 0
                    ? idxView.byteStride
                    : tinygltf::GetComponentSizeInBytes(idxAccessor.componentType);

                for (size_t i = 0; i < idxAccessor.count; ++i)
                {
                    uint32_t index = 0;
                    const uint8_t* elemPtr = basePtr + i * stride;

                    switch (idxAccessor.componentType)
                    {
                    case TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT:
                        index = *reinterpret_cast<const uint32_t*>(elemPtr);
                        break;

                    case TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT:
                        index = *reinterpret_cast<const uint16_t*>(elemPtr);
                        break;

                    case TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE:
                        index = *reinterpret_cast<const uint8_t*>(elemPtr);
                        break;

                    default:
                        assert(false && "Unsupported index component type");
                    }

                    enginePrim.indices.push_back(index);
                }
            }
            engineMesh.primitives.push_back(enginePrim);
        }
        outModel.cpuMeshes.push_back(engineMesh);
    }
    return true;
}

// 4. 노드 데이터 및 초기 Transform 추출
bool ModelLoader::ParseNodes(const tinygltf::Model& gltf, Model& outModel)
{
    for (const auto& gltfNode : gltf.nodes) {
        Node engineNode;
        engineNode.meshIndex = gltfNode.mesh;
        engineNode.children = gltfNode.children;

        // Transform 정보 추출 (Matrix 혹은 T/R/S)
        if (gltfNode.matrix.size() == 16) {
            glm::mat4 matrix = glm::make_mat4(gltfNode.matrix.data());
            glm::vec3 skew; glm::vec4 perspective;
            glm::decompose(matrix, engineNode.transform.scale, engineNode.transform.rotation,
                engineNode.transform.position, skew, perspective);
        }
        else {
            if (gltfNode.translation.size() == 3)
                engineNode.transform.position = glm::make_vec3(gltfNode.translation.data());
            if (gltfNode.rotation.size() == 4)
                engineNode.transform.rotation = glm::make_quat(gltfNode.rotation.data());
            if (gltfNode.scale.size() == 3)
                engineNode.transform.scale = glm::make_vec3(gltfNode.scale.data());
        }
        outModel.nodes.push_back(engineNode);
    }
    return true;
}

// 5. 씬 루트로부터 재귀적 행렬 계산 시작
bool ModelLoader::ParseSceneRoot(const tinygltf::Model& gltf, Model& outModel)
{
    int sceneIdx = gltf.defaultScene > -1 ? gltf.defaultScene : 0;
    const tinygltf::Scene& scene = gltf.scenes[sceneIdx];

    for (int rootNodeIdx : scene.nodes) {
        ParseNodesRecursive(gltf, rootNodeIdx, glm::mat4(1.0f), outModel);
    }
    return true;
}

// 6. 재귀 함수: 부모의 행렬을 자식에게 전달하여 월드 좌표 계산
void ModelLoader::ParseNodesRecursive(const tinygltf::Model& gltf, int nodeIdx, glm::mat4 parentMatrix, Model& outModel)
{
    Node& node = outModel.nodes[nodeIdx];

    glm::mat4 T = glm::translate(glm::mat4(1.0f), node.transform.position);
    glm::mat4 R = glm::toMat4(node.transform.rotation);
    glm::mat4 S = glm::scale(glm::mat4(1.0f), node.transform.scale);

    glm::mat4 localMatrix = T * R * S;
    glm::mat4 worldMatrix = parentMatrix * localMatrix;

    // 🔥 반드시 저장
    node.worldMatrix = worldMatrix;
    // 필요하다면 여기서 worldMatrix를 이용해 정점 좌표를 미리 변환하거나, 
    // 나중에 렌더링 시점에 사용할 수 있도록 Node 구조체에 worldMatrix를 저장할 수 있습니다.

    for (int childIdx : node.children) {
        ParseNodesRecursive(gltf, childIdx, worldMatrix, outModel);
    }
}

//UploadModelToGPU
bool VkMain::UploadModelToGPU(Model& model)
{
    model.gpuMeshes.clear();

    uint32_t meshIdx = 0;

    for (const Mesh& mesh : model.cpuMeshes)
    {
        uint32_t primIdx = 0;
        for (const MeshPrimitive& prim : mesh.primitives)
        {
            GPUMesh gpu{};

            VkDeviceSize vSize = sizeof(Vertex) * prim.vertices.size();
            VkDeviceSize iSize = sizeof(uint32_t) * prim.indices.size();

            // ----------------------------
            // 1. Vertex Staging Buffer
            // ----------------------------
            VkBuffer vStage;
            VkDeviceMemory vStageMem;

            CreateBuffer(
                vSize,
                VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                vStage,
                vStageMem
            );

            void* data;
            vkMapMemory(device, vStageMem, 0, vSize, 0, &data);
            memcpy(data, prim.vertices.data(), (size_t)vSize);
            vkUnmapMemory(device, vStageMem);

            // ----------------------------
            // 2. Vertex GPU Buffer
            // ----------------------------
            CreateBuffer(
                vSize,
                VK_BUFFER_USAGE_VERTEX_BUFFER_BIT |
                VK_BUFFER_USAGE_TRANSFER_DST_BIT,
                VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                gpu.vertexBuffer,
                gpu.vertexMemory
            );

            CopyBuffer(vStage, gpu.vertexBuffer, vSize);

            vkDestroyBuffer(device, vStage, nullptr);
            vkFreeMemory(device, vStageMem, nullptr);

            // ----------------------------
            // 3. Index Buffer (있을 경우)
            // ----------------------------
            if (!prim.indices.empty())
            {
                VkBuffer iStage;
                VkDeviceMemory iStageMem;

                CreateBuffer(
                    iSize,
                    VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                    VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                    iStage,
                    iStageMem
                );

                vkMapMemory(device, iStageMem, 0, iSize, 0, &data);
                memcpy(data, prim.indices.data(), (size_t)iSize);
                vkUnmapMemory(device, iStageMem);

                CreateBuffer(
                    iSize,
                    VK_BUFFER_USAGE_INDEX_BUFFER_BIT |
                    VK_BUFFER_USAGE_TRANSFER_DST_BIT,
                    VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                    gpu.indexBuffer,
                    gpu.indexMemory
                );

                CopyBuffer(iStage, gpu.indexBuffer, iSize);

                vkDestroyBuffer(device, iStage, nullptr);
                vkFreeMemory(device, iStageMem, nullptr);

                gpu.indexCount = static_cast<uint32_t>(prim.indices.size());
            }
            else {
                gpu.indexBuffer = VK_NULL_HANDLE;
                gpu.indexMemory = VK_NULL_HANDLE;
                gpu.indexCount = 0;
            }

            model.gpuMeshes.push_back(gpu);
            primIdx++;
        }
        meshIdx++;
    }

    std::cout << "[UPLOAD] gpuMeshes=" << model.gpuMeshes.size() << "\n";
    return true;
}

void VkMain::RenderModel(VkCommandBuffer cmd, const Model& model)
{
    VkDeviceSize offsets[] = { 0 };

    for (const Node& node : model.nodes)
    {
        if (node.meshIndex < 0) continue;

        const GPUMesh& mesh = model.gpuMeshes[node.meshIndex];

        // Vertex
        vkCmdBindVertexBuffers(
            cmd,
            0,
            1,
            &mesh.vertexBuffer,
            offsets
        );

        // Index
        if (mesh.indexCount > 0)
        {
            vkCmdBindIndexBuffer(
                cmd,
                mesh.indexBuffer,
                0,
                VK_INDEX_TYPE_UINT32
            );
        }

        // 여기서 node.worldMatrix를
        // push constant or UBO로 넘길 수 있음

        if (mesh.indexCount > 0)
        {
            vkCmdDrawIndexed(cmd, mesh.indexCount, 1, 0, 0, 0);
        }
        else
        {
            vkCmdDraw(cmd,
                static_cast<uint32_t>(mesh.indexCount),
                1, 0, 0);
        }
    }
}

void VkMain::DestroyModelGPU(Model& model)
{
    for (auto& mesh : model.gpuMeshes)
    {
        if (mesh.vertexBuffer)
            vkDestroyBuffer(device, mesh.vertexBuffer, nullptr);
        if (mesh.vertexMemory)
            vkFreeMemory(device, mesh.vertexMemory, nullptr);

        if (mesh.indexBuffer)
            vkDestroyBuffer(device, mesh.indexBuffer, nullptr);
        if (mesh.indexMemory)
            vkFreeMemory(device, mesh.indexMemory, nullptr);
    }
    model.gpuMeshes.clear();
}