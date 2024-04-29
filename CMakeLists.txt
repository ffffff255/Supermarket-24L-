cmake_minimum_required(VERSION 3.12)
SET(GCC_COMPILE_FLAGS "-Wall -Werror -Wpedantic -std=c++20 -g")
SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} ${GCC_COMPILE_FLAGS}")
project(SupermarketSimulation)

add_executable(simulation src/main.cpp 
src/human/human.cpp src/human/client.cpp src/human/employee.cpp src/human/cashier.cpp src/human/assistant.cpp 
src/customer_service_point.cpp src/register.cpp src/supermarket.cpp
src/product/product.cpp  src/product/drink_product.cpp src/product/food_product.cpp src/product/hygiene_product.cpp src/product/snack_product.cpp
src/bill/bill.cpp src/bill/receipt.cpp src/bill/invoice.cpp)
add_executable(test_human tests/test_human.cpp src/human/human.cpp)
find_package(Catch2 3 REQUIRED)

target_link_libraries(test_human PRIVATE Catch2::Catch2WithMain)
