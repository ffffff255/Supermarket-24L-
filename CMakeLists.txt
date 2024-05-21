cmake_minimum_required(VERSION 3.12)
SET(GCC_COMPILE_FLAGS "-Wall -Werror -Wpedantic -std=c++20 -g")
SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} ${GCC_COMPILE_FLAGS}")
project(SupermarketSimulation)

add_executable(simulation src/main.cpp 
src/simulation.cpp
src/supermarket.cpp
src/human/human.cpp src/human/client.cpp src/human/employee.cpp src/human/cashier.cpp src/human/assistant.cpp 
src/service_point/customer_service_point.cpp src/service_point/register.cpp src/service_point/help_desk.cpp
src/product/product.cpp  src/product/drink_product.cpp src/product/food_product.cpp src/product/hygiene_product.cpp src/product/snack_product.cpp
src/bill/bill.cpp src/bill/receipt.cpp src/bill/invoice.cpp
src/errors.cpp)
add_executable(test_human tests/human/test_human.cpp src/human/human.cpp)
add_executable(test_client tests/human/test_human.cpp src/human/human.cpp src/human/client.cpp src/product/product.cpp  src/product/drink_product.cpp src/product/food_product.cpp src/product/hygiene_product.cpp src/product/snack_product.cpp)
add_executable(test_cashier tests/human/test_human.cpp src/human/human.cpp src/human/client.cpp src/human/employee.cpp src/human/cashier.cpp src/product/product.cpp  src/product/drink_product.cpp src/product/food_product.cpp src/product/hygiene_product.cpp src/product/snack_product.cpp)
add_executable(test_products tests/test_product.cpp src/product/product.cpp src/product/drink_product.cpp src/product/snack_product.cpp src/product/hygiene_product.cpp src/product/food_product.cpp)
find_package(Catch2 3 REQUIRED)

target_link_libraries(test_human PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_client PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_cashier PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_products PRIVATE Catch2::Catch2WithMain)
