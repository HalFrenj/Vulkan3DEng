#pragma once
#include "VulkanMain/EngineAPI/RenderAPI/SPSCQueue.h"
#include "RenderSignals.h"

namespace vk3d::render
{
    constexpr size_t ENGINE_SIGNAL_CAPACITY = 4096;

    using EngineSignal = SignalHeader;

    class EngineSignalQueue
    {
    public:
        template<typename T>
        static inline bool Push(const T& sig)
        {
            return queue.push(
                reinterpret_cast<const EngineSignal&>(sig)
            );
        }

        static inline bool Pop(EngineSignal& out)
        {
            return queue.pop(out);
        }

    private:
        static SPSCQueue<EngineSignal, ENGINE_SIGNAL_CAPACITY> queue;
    };
}