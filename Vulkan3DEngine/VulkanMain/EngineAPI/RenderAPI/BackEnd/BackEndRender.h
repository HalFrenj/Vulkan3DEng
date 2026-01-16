#pragma once

namespace vk3d::render
{
    class RenderBackend
    {
    public:
        static void Init();
        static void Shutdown();

        static void ConsumeSignals();   // ★ 핵심
        static void BuildFrame();       // DrawPacket 생성
        static void RenderFrame();      // CommandBuffer 기록 + Submit
    };
}