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

# Shared code: everything in src except main.cpp
file(GLOB SOURCES "src/*.cpp")
list(FILTER SOURCES EXCLUDE REGEX "main\\.cpp$")
add_library(core ${SOURCES})

# The main program
add_executable(program src/main.cpp)
target_link_libraries(program core)

# The tests
add_executable(tests tests/test_page.cpp)
target_link_libraries(tests core)
