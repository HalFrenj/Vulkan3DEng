#pragma once
#include <atomic>
#include <cstddef>
#include <type_traits>

// ============================================================
// SPSC Lock-free Ring Buffer
// - Single Producer
// - Single Consumer
// - Acquire / Release Memory Semantics
// ============================================================

template<typename T, size_t Capacity>
class SPSCQueue
{
    static_assert((Capacity& (Capacity - 1)) == 0,
        "Capacity must be power of two");
    static_assert(std::is_trivially_copyable_v<T>,
        "T must be trivially copyable (POD recommended)");

public:
    SPSCQueue() = default;

    // --------------------------------------------------------
    // Producer side
    // --------------------------------------------------------
    inline bool push(const T& value) noexcept
    {
        const size_t h = head.load(std::memory_order_relaxed);
        const size_t next = (h + 1) & mask;

        // queue full?
        if (next == tail.load(std::memory_order_acquire))
            return false;

        buffer[h] = value;

        // publish
        head.store(next, std::memory_order_release);
        return true;
    }

    // --------------------------------------------------------
    // Consumer side
    // --------------------------------------------------------
    inline bool pop(T& out) noexcept
    {
        const size_t t = tail.load(std::memory_order_relaxed);

        // queue empty?
        if (t == head.load(std::memory_order_acquire))
            return false;

        out = buffer[t];

        // consume
        tail.store((t + 1) & mask, std::memory_order_release);
        return true;
    }

    // --------------------------------------------------------
    // Utilities
    // --------------------------------------------------------
    inline bool empty() const noexcept
    {
        return head.load(std::memory_order_acquire) ==
            tail.load(std::memory_order_acquire);
    }

    inline size_t size() const noexcept
    {
        const size_t h = head.load(std::memory_order_acquire);
        const size_t t = tail.load(std::memory_order_acquire);
        return (h - t) & mask;
    }

private:
    static constexpr size_t mask = Capacity - 1;

    // cache line separation (false sharing ¹æÁö)
    alignas(64) std::atomic<size_t> head{ 0 };
    alignas(64) std::atomic<size_t> tail{ 0 };

    alignas(64) T buffer[Capacity];
};
