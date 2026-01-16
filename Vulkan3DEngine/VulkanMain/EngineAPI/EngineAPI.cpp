
#include <iostream>
#include <stdexcept>
#include "VulkanMain/EngineAPI/EngineAPI.h"

// 내부용 (외부에 절대 노출 X)
#include "VulkanMain/EngineAPI/RenderAPI/BackEnd/RenderSignals.h"
#include "VulkanMain/EngineAPI/RenderAPI/BackEnd/RenderSignalQueue.h"

namespace vk3d
{
    bool Engine_Init()
    {
        vk3d::render::EngineSignal_Init sig{};
        return vk3d::render::EngineSignalQueue::Push(sig);
    }

    void Engine_Shutdown()
    {
        vk3d::render::EngineSignal_Shutdown sig{};
        vk3d::render::EngineSignalQueue::Push(sig);
    }

    void Engine_Tick(float deltaTime)
    {
        vk3d::render::EngineSignal_Tick sig{};
        sig.deltaTime = deltaTime;
        vk3d::render::EngineSignalQueue::Push(sig);
    }
}