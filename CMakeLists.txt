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
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

# Include public API
target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

# Tests and benchmarks
option(BUILD_TESTS "Build unit tests and benchmarks" ON)

if(BUILD_TESTS)
    add_subdirectory(tests)
endif()