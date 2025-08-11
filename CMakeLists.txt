cmake_minimum_required(VERSION 3.12)

project(MemoryAllocators)

# Set language features
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Create library from sources
add_library(${PROJECT_NAME} STATIC
    src/linear_allocator.cpp
)

# Include public API
target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)