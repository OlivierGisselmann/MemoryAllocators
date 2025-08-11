#pragma once

#include <cassert>
#include <cstdint>

namespace MemoryAllocator
{
    inline std::size_t MemoryAlign(std::size_t size, std::size_t alignment)
    {
        const auto alignmentMask = alignment - 1;
        return (size + alignmentMask) & ~alignmentMask;
    }
}