cmake_minimum_required(VERSION 3.12)
SET(GCC_COMPILE_FLAGS "-Wall -Werror -Wpedantic -std=c++20 -g")
SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} ${GCC_COMPILE_FLAGS}")
project(SupermarketSimulation)

add_executable(simulation src/main.cpp src/human/human.cpp)
add_executable(test_human  tests/test_human.cpp src/human/human.cpp )

find_package(Catch2 3 REQUIRED)

# These tests can use the Catch2-provided main
target_link_libraries(test_human PRIVATE Catch2::Catch2WithMain)
