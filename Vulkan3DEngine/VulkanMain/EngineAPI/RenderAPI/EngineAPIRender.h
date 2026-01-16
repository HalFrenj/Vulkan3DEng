#pragma once
#include <stdint.h>

namespace vk3d
{
    using EntityID = uint32_t;
    using MeshID = uint32_t;
    using MaterialID = uint32_t;

    // ================================
    // Render State Signals
    // ================================
    struct RenderTransform
    {
        float px, py, pz;
        float rx, ry, rz;
        float sx, sy, sz;
    };

    // ================================
    // Renderer API (Signal Only)
    // ================================
    void Renderer_SetVisible(EntityID id, bool visible);
    void Renderer_SetTransform(EntityID id, const RenderTransform& t);

    void Renderer_BindMesh(EntityID id, MeshID mesh);
    void Renderer_BindMaterial(EntityID id, MaterialID material);

    void Renderer_RequestDraw(EntityID id);   // draw intent only
}