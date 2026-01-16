#pragma once
#include <stdint.h>

#ifdef VK3D_ENGINE_EXPORT
#define VK3D_API __declspec(dllexport)
#else
#define VK3D_API __declspec(dllimport)
#endif

namespace vk3d
{
    using EntityID = uint32_t;

    // ================================
    // Engine Lifecycle (Frame Fence)
    // ================================
    VK3D_API bool Engine_Init();
    VK3D_API void Engine_Shutdown();
    VK3D_API void Engine_Tick(float deltaTime);

    // ================================
    // World / Entity Signals
    // ================================
    VK3D_API EntityID World_CreateEntity();
    VK3D_API void     World_DestroyEntity(EntityID id);

    VK3D_API void World_SetPosition(EntityID id, float x, float y, float z);
    VK3D_API void World_SetRotation(EntityID id, float pitch, float yaw, float roll);

    // ================================
    // Render Signals
    // ================================
    VK3D_API void Render_LoadModel(EntityID id, const char* path);
    VK3D_API void Render_SetVisible(EntityID id, bool visible);

    // ================================
    // Camera Signals
    // ================================
    VK3D_API void Camera_SetMain(EntityID id);
    VK3D_API void Camera_SetFOV(float fov);
}