cmake_minimum_required(VERSION 3.0)
project(mariodb)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)

# Add warnings as errors
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Add include directory
include_directories(include)

# Gather all source files
file(GLOB SOURCES "src/*.cpp")

# Add executable
add_executable(program ${SOURCES})
