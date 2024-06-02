cmake_minimum_required(VERSION 3.12)
SET(GCC_COMPILE_FLAGS "-Wall -Werror -Wpedantic -std=c++20 -g")
SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} ${GCC_COMPILE_FLAGS}")
project(SupermarketSimulation)

add_executable(simulation src/main.cpp 
src/classes/simulation.cpp
src/classes/supermarket.cpp
src/classes/human/human.cpp src/classes/human/client.cpp src/classes/human/employee.cpp src/classes/human/cashier.cpp src/classes/human/assistant.cpp src/classes/register.cpp 
src/classes/product.cpp
src/classes/bill/bill.cpp src/classes/bill/receipt.cpp src/classes/bill/invoice.cpp
src/classes/price.cpp
src/classes/section.cpp
src/classes/output.cpp
src/classes/errors.cpp)
add_executable(test_human tests/human/test_human.cpp src/classes/human/human.cpp)
add_executable(test_client tests/human/test_human.cpp src/classes/human/human.cpp src/classes/human/client.cpp src/classes/product.cpp)
add_executable(test_cashier tests/human/test_human.cpp src/classes/human/human.cpp src/classes/human/client.cpp src/classes/human/employee.cpp src/classes/human/cashier.cpp src/classes/product.cpp)
add_executable(test_products tests/test_product.cpp src/classes/product.cpp)
find_package(Catch2 3 REQUIRED)

target_link_libraries(test_human PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_client PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_cashier PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_products PRIVATE Catch2::Catch2WithMain)
