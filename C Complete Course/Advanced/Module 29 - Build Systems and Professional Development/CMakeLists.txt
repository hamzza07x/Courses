# CMake build for Module 29.  Usage: cmake -S . -B build && cmake --build build && ./build/app
cmake_minimum_required(VERSION 3.16)
project(Module29 VERSION 1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)                       # -std=c17 instead of gnu17

add_library(greet STATIC libgreet.c)              # use SHARED for a shared library
target_include_directories(greet PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(app build_systems_and_professional_development.c)
target_link_libraries(app PRIVATE greet)

if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic)
  target_compile_options(greet PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_test(NAME smoke COMMAND app)
