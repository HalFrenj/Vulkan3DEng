#include "RenderWorld.h"

using namespace vk3d::render;

void RenderWorld::Clear()
{
    entities.clear();
    drawList.clear();
}

void RenderWorld::SetTransform(EntityID id,
    float px, float py, float pz,
    float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    auto& e = entities[id];
    e.transform = { px, py, pz, rx, ry, rz, sx, sy, sz };
}

void RenderWorld::BindMesh(EntityID id, uint32_t mesh)
{
    entities[id].mesh = mesh;
}

void RenderWorld::BindMaterial(EntityID id, uint32_t material)
{
    entities[id].material = material;
}

void RenderWorld::SetVisible(EntityID id, bool visible)
{
    entities[id].visible = visible;
}

void RenderWorld::MarkDrawRequested(EntityID id)
{
    entities[id].drawRequested = true;
}

void RenderWorld::BuildDrawList()
{
    drawList.clear();

    for (auto& [id, e] : entities)
    {
        if (!e.visible || !e.drawRequested)
            continue;

        DrawItem item;
        item.entity = id;
        item.mesh = e.mesh;
        item.material = e.material;
        item.transform = e.transform;

        drawList.push_back(item);

        e.drawRequested = false; // consume
    }
}

const std::vector<DrawItem>& RenderWorld::GetDrawList() const
{
    return drawList;
}