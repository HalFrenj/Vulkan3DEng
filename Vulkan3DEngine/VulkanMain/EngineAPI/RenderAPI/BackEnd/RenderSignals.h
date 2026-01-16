#pragma once
#include <stdint.h>

namespace vk3d::render
{
    enum class SignalType : uint8_t
    {
        Init,
        Shutdown,
        Tick,

        CreateEntity,
        DestroyEntity,

        SetPosition,
        SetRotation,

        LoadModel,
        SetVisible,

        BindMesh,
        BindMaterial,
        RequestDraw,

        SetMainCamera,
        SetCameraFOV
    };

    struct EngineSignal
    {
        SignalType type;

        union
        {
            // ================================
            // Engine lifecycle
            // ================================
            struct
            {

            } init;

            struct
            {

            } shutdown;

            struct
            {
                float deltaTime;
            } tick;

            // ================================
            // World / Entity
            // ================================
            struct
            {
                uint32_t id;
            } createEntity;

            struct
            {
                uint32_t id;
            } destroyEntity;

            struct
            {
                uint32_t id;
                float x, y, z;
            } setposition;

            struct 
            {
                uint32_t id;
                float pitch, yaw, roll;
            } setrotation;

            // ================================
            // Rendering
            // ================================
            struct //Backend 즉시 복사 필수 English:Backend Must Copy 
            {
                uint32_t id;
                const char* path; // Backend에서 복사
            } loadmodel;

            struct
            {
                uint32_t id;
                uint8_t visible;
            } setvisible;

            struct
            {
                uint32_t id;
            } setmaincamera;

            struct
            {
                float fov;
            } setcamerafov;
        };
    };
}