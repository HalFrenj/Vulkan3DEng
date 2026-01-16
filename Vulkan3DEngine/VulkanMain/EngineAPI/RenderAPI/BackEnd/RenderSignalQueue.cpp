#include "RenderSignalQueue.h"

namespace vk3d
{
    SPSCQueue<vk3d::render::EngineSignal, ENGINE_SIGNAL_CAPACITY>
        vk3d::render::EngineSignalQueue::queue;
}