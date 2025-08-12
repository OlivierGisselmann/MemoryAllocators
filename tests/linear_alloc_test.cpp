#include <catch2/catch_test_macros.hpp>

#include <allocators/linear_allocator.hpp>

TEST_CASE( "Unable to allocate an empty size", "[linear_alloc]")
{
    MemoryAllocator::LinearAllocator allocator(64);

    int* data = allocator.Allocate<int>(0, 8);

    REQUIRE(data == nullptr);
}

TEST_CASE( "Can allocate and retrieve values", "[linear_alloc]")
{
    MemoryAllocator::LinearAllocator allocator(512);

    char* word = allocator.Allocate<char>(16, 8);

    for(int i = 0; i < 16; ++i)
    {
        word[i] = i;
    }

    for(int i = 0; i < 16; ++i)
    {
        REQUIRE(word[i] == i);
    }
}

TEST_CASE( "Memory is marked as 0xFFFFFFFF when cleared", "[linear_alloc]")
{
    MemoryAllocator::LinearAllocator allocator(512);

    char* word = allocator.Allocate<char>(16, 8);

    for(int i = 0; i < 16; ++i)
    {
        word[i] = i;
    }
    
    allocator.Clear();

    for(int i = 0; i < 16; ++i)
    {
        REQUIRE(word[i] == 0xFFFFFFFF);
    }
}

TEST_CASE( "Buffer overflow is prevented", "[linear_alloc]")
{
    MemoryAllocator::LinearAllocator allocator(8);

    double* data = allocator.Allocate<double>(32, 16);

    REQUIRE(data == nullptr);
}