cmake_minimum_required(VERSION 3.22)
project(cpp_snake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable warnings
if (MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find packages provided by vcpkg manifest
find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System)
find_package(fmt CONFIG REQUIRED)

add_executable(cpp_snake
    src/main.cpp
    src/Game.cpp
    src/Snake.cpp
)

target_include_directories(cpp_snake PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(cpp_snake PRIVATE SFML::Graphics SFML::Window SFML::System fmt::fmt)

# Tests (logic-only; no SFML)
include(CTest)
find_package(Catch2 3 CONFIG REQUIRED)
add_executable(tests
    tests/test_snake.cpp
    src/Snake.cpp
)
target_include_directories(tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(tests PRIVATE Catch2::Catch2WithMain fmt::fmt)
add_test(NAME snake_tests COMMAND tests)