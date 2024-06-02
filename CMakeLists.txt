cmake_minimum_required(VERSION 3.12)
SET(GCC_COMPILE_FLAGS "-Wall -Werror -Wpedantic -std=c++20 -g")
SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} ${GCC_COMPILE_FLAGS}")
project(SupermarketSimulation)

add_executable(supermarket_sim src/main.cpp
src/classes/bill/bill.cpp src/classes/bill/invoice.cpp src/classes/bill/receipt.cpp
src/classes/human/human.cpp src/classes/human/employee.cpp src/classes/human/client.cpp
src/classes/human/cashier.cpp src/classes/human/assistant.cpp src/classes/human/storeman.cpp
src/classes/human/new_client.cpp src/classes/human/scrooge_client.cpp
src/classes/errors.cpp src/classes/output.cpp src/classes/price.cpp src/classes/section.cpp
src/classes/product.cpp src/classes/register.cpp
src/classes/supermarket.cpp src/classes/simulation.cpp)
add_executable(tests
tests/human/test_human.cpp src/classes/human/human.cpp
tests/human/test_client.cpp src/classes/human/client.cpp
tests/human/test_cashier.cpp src/classes/human/cashier.cpp
tests/test_product.cpp src/classes/product.cpp)
find_package(Catch2 3 REQUIRED)

target_link_libraries(test_human PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_client PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_cashier PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_products PRIVATE Catch2::Catch2WithMain)
