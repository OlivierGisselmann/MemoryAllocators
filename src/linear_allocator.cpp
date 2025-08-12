#include <allocators/linear_allocator.hpp>

#include "mem_utils.hpp"

namespace MemoryAllocator
{
    LinearAllocator::LinearAllocator(std::size_t size)
    {
        mMemory = (std::uint8_t*)malloc(size);
        mTotalSize = size;
        mAllocatedSize = 0;
    }

    LinearAllocator::~LinearAllocator()
    {
        Clear();
        free(mMemory);
    }

    template<typename T>
    T* LinearAllocator::Allocate(std::size_t size, std::size_t alignment) noexcept
    {
        if(!size > 0)
            return nullptr;
        
        const auto newStart = MemoryAlign(mAllocatedSize, alignment);

        assert(newStart < mTotalSize); // Prevent buffer overflow

        const auto newAllocatedSize = newStart + size;

        if(newAllocatedSize > mTotalSize)
            return nullptr;

        mAllocatedSize = newAllocatedSize;

        return mMemory + newStart;
    }

    void LinearAllocator::Clear()
    {
        mAllocatedSize = 0;

        for(int i = 0; i < mTotalSize; ++i)
        {
            mMemory[i] = 0xFFFFFFFF;
        }
    }
}