#include "BackEndRender.h"
#include "RenderSignals.h"
#include "RenderSignalQueue.h"
#include "VulkanMain/EngineAPI/RenderAPI/RenderWorld/RenderWorld.h"

// 내부 렌더 자료구조
// #include "Backend/RenderWorld.h"
#include "VulkanMain/Main/Main.h"

using namespace vk3d::render;

VkMain vkmbackend;

namespace
{
    RenderWorld g_renderWorld;
}

void RenderBackend::Init()
{
    vkmbackend.init();
    g_renderWorld.Clear();
}

void RenderBackend::Shutdown()
{
    vkmbackend.shutdown();
}

void RenderBackend::ConsumeSignals()
{
    EngineSignal h;

    while (EngineSignalQueue::Pop(h))
    {
        switch (h.type)
        {
        case h.setvisible:
        {
            auto& s = reinterpret_cast<EngineSignal_SetVisible&>(h);
            g_renderWorld.SetVisible(s.entity, s.visible);
            break;
        }

        case EngineSignalType::SetPosition:
        {
            auto& s = reinterpret_cast<Signal_SetTransform&>(h);
            g_renderWorld.SetTransform(
                s.entity,
                s.px, s.py, s.pz,
                s.rx, s.ry, s.rz,
                s.sx, s.sy, s.sz
            );
            break;
        }

        case EngineSignalType::BindMesh:
        {
            auto& s = reinterpret_cast<Signal_BindMesh&>(h);
            g_renderWorld.BindMesh(s.entity, s.mesh);
            break;
        }

        case EngineSignalType::BindMaterial:
        {
            auto& s = reinterpret_cast<Signal_BindMaterial&>(h);
            g_renderWorld.BindMaterial(s.entity, s.material);
            break;
        }

        case EngineSignalType::RequestDraw:
        {
            auto& s = reinterpret_cast<Signal_RequestDraw&>(h);
            g_renderWorld.MarkDrawRequested(s.entity);
            break;
        }
        }
    }
}