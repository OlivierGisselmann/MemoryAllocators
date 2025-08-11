#include <catch2/catch_test_macros.hpp>

#include <allocators/linear_allocator.hpp>

TEST_CASE( "Unable to allocate an empty size", "[linear_alloc]")
{
    MemoryAllocator::LinearAllocator allocator(64);

    void* data = allocator.Allocate(0, 8);

    REQUIRE(data == nullptr);
}

TEST_CASE( "Can allocate and retrieve values", "[linear_alloc]")
{
    MemoryAllocator::LinearAllocator allocator(512);

    char* word = (char*)allocator.Allocate(16, 8);

    for(int i = 0; i < 16; ++i)
    {
        word[i] = i;
    }

    for(int i = 0; i < 16; ++i)
    {
        REQUIRE(word[i] == i);
    }
}

TEST_CASE( "Memory is marked as 0x0000000 when cleared", "[linear_alloc]")
{
    MemoryAllocator::LinearAllocator allocator(512);

    char* word = (char*)allocator.Allocate(16, 8);

    for(int i = 0; i < 16; ++i)
    {
        word[i] = i;
    }
    
    allocator.Clear();

    for(int i = 0; i < 16; ++i)
    {
        REQUIRE(word[i] == 0x00000000);
    }
}

TEST_CASE( "Buffer overflow is prevented", "[linear_alloc]")
{
    MemoryAllocator::LinearAllocator allocator(8);

    void* data = allocator.Allocate(32, 16);

    REQUIRE(data == nullptr);
}