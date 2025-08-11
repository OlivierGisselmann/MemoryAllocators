#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>

namespace MemoryAllocator
{
    class LinearAllocator
    {
    public:
        explicit LinearAllocator(std::size_t size);
        ~LinearAllocator();

        void* Allocate(std::size_t size, std::size_t alignment) noexcept;

        void Clear();

    private:
        std::uint8_t* mMemory = nullptr;
        std::size_t mTotalSize = 0;
        std::size_t mAllocatedSize = 0;
    };
}