# Custom C++ Memory Allocators

**-- REPOSITORY IN PROGRESS --**

## Overview
This project is a hands-on implementation of several memory allocation strategies in C++.  
It demonstrates how low-level memory management works under the hood and compares the performance trade-offs between different allocation techniques.

---

## Implemented Allocators

- **Linear Allocator**  
  Allocates memory in a simple stack-like fashion. Extremely fast but cannot free individual allocations.

- **Stack Allocator**  
  Works like a call stack; allocations and deallocations happen in LIFO order.

- **Pool Allocator**  
  Allocates fixed-size chunks from a preallocated memory pool. Ideal for objects of uniform size.

- **Free List Allocator**  
  Keeps track of free blocks in a linked list. Flexible but may suffer from fragmentation.

- **Buddy Allocator** 
  Splits memory into power-of-two sized blocks to reduce fragmentation.

## Key Features
- No dependencies beyond the C++ standard library
- Configurable block sizes and alignment
- Debug mode with memory usage statistics
- Benchmark suite comparing allocators to `new`/`delete` and `malloc`/`free`

## Example usage
```cpp
#include <allocators/linear_allocator.hpp>

int main() {
    MemoryAllocator::LinearAllocator allocator(4 * 1024); // 4kB

    int* data = allocator.Allocate<int>(sizeof(int) * 16, 4); // Allocate 16 int

    data[0] = 42; // Access allocated memory

    allocator.Clear(); // Clear memory
}
```

## Benchmarks

| Allocator       | Allocation Time (ns) | Deallocation Time (ns) |
|-----------------|----------------------|------------------------|
| Linear          | 15                   | 0 (reset only)         |
| Stack           | 20                   | 10                     |
| Pool            | 30                   | 15                     |
| Free List       | 50                   | 45                     |
| malloc/free     | 120                  | 110                    |

*(Numbers are illustrative; see `benchmarks/` for real data.)*

## Requirements

- C++17 or newer
- CMake 3.12 or newer

## Build instructions

This project is built using CMake. Everything is going to be built into a static library that you can link against your own executable.
```
# Build the library
cmake -S . -B out -G Ninja

# Build tests and benchmarks as well
cmake -S . -B out -G Ninja -DBUILD_TESTS=ON
```

## Future Work

- Implement thread-safe versions
- Add slab allocator
- Integrate memory debugging tools
- Visualize fragmentation patterns

## Credits

TODO - Add resources used for this project
