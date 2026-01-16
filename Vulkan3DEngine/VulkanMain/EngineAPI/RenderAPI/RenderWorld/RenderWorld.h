#pragma once
#include <unordered_map>
#include <vector>
#include <stdint.h>

namespace vk3d::render
{
    using EntityID = uint32_t;

    struct RenderTransform
    {
        float px, py, pz;
        float rx, ry, rz;
        float sx, sy, sz;
    };

    struct RenderEntity
    {
        RenderTransform transform{};
        uint32_t mesh = 0;
        uint32_t material = 0;
        bool visible = true;
        bool drawRequested = false;
    };

    struct DrawItem
    {
        EntityID entity;
        uint32_t mesh;
        uint32_t material;
        RenderTransform transform;
    };

    class RenderWorld
    {
    public:
        void Clear();

        void SetTransform(EntityID id,
            float px, float py, float pz,
            float rx, float ry, float rz,
            float sx, float sy, float sz);

        void BindMesh(EntityID id, uint32_t mesh);
        void BindMaterial(EntityID id, uint32_t material);
        void SetVisible(EntityID id, bool visible);
        void MarkDrawRequested(EntityID id);

        void BuildDrawList();

        const std::vector<DrawItem>& GetDrawList() const;

    private:
        std::unordered_map<EntityID, RenderEntity> entities;
        std::vector<DrawItem> drawList;
    };
}