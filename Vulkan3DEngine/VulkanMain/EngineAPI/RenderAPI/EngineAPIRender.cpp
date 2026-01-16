#include "EngineAPIRender.h"
#include "VulkanMain/EngineAPI/RenderAPI/BackEnd/RenderSignalQueue.h"
#include "VulkanMain/EngineAPI/RenderAPI/BackEnd/RenderSignals.h"

using namespace vk3d;
using namespace vk3d::render;

void Renderer_SetVisible(EntityID id, bool visible)
{
    Signal_SetVisible s{};
    s.h = { SignalType::SetVisible, id };
    s.visible = visible;

    RenderSignalQueue::Push(s);
}

void Renderer_SetTransform(EntityID id, const RenderTransform& t)
{
    Signal_SetTransform s{};
    s.h = { SignalType::SetTransform, id };
    s.px = t.px; s.py = t.py; s.pz = t.pz;
    s.rx = t.rx; s.ry = t.ry; s.rz = t.rz;
    s.sx = t.sx; s.sy = t.sy; s.sz = t.sz;

    RenderSignalQueue::Push(s);
}

void Renderer_BindMesh(EntityID id, MeshID mesh)
{
    Signal_BindMesh s{};
    s.h = { SignalType::BindMesh, id };
    s.mesh = mesh;

    RenderSignalQueue::Push(s);
}

void Renderer_BindMaterial(EntityID id, MaterialID material)
{
    Signal_BindMaterial s{};
    s.h = { SignalType::BindMaterial, id };
    s.material = material;

    RenderSignalQueue::Push(s);
}

void Renderer_RequestDraw(EntityID id)
{
    Signal_RequestDraw s{};
    s.h = { SignalType::RequestDraw, id };

    RenderSignalQueue::Push(s);
}