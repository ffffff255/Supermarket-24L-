cmake_minimum_required(VERSION 3.12)
SET(GCC_COMPILE_FLAGS "-Wall -Werror -Wpedantic -std=c++20 -g")
SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} ${GCC_COMPILE_FLAGS}")
project(SupermarketSimulation)

add_executable(simulation src/main.cpp 
src/classes/human/human.cpp src/classes/human/employee.cpp
src/classes/human/client.hpp 
src/classes/human/scrooge_client.hpp 
src/classes/human/new_client.hpp 
src/classes/human/assistant.hpp
src/classes/human/cashier.hpp src/classes/human/storeman.hpp
src/classes/product.cpp
src/classes/action.cpp
src/classes/bill/bill.cpp src/classes/bill/invoice.cpp
src/classes/price.cpp
src/classes/section.cpp
src/classes/output.cpp
src/classes/errors.cpp)
add_executable(test_human src/classes/product.cpp tests/human/test_assistant.cpp
tests/human/test_human.cpp src/classes/human/human.cpp src/classes/human/employee.cpp
tests/human/test_client.cpp tests/human/test_cashier.cpp src/classes/action.cpp
src/classes/errors.cpp src/classes/section.cpp src/classes/price.cpp src/classes/bill/invoice.cpp src/classes/bill/bill.cpp )
add_executable(test_products tests/test_product.cpp src/classes/product.cpp src/classes/action.cpp
src/classes/errors.cpp src/classes/section.cpp src/classes/price.cpp src/classes/bill/invoice.cpp src/classes/bill/bill.cpp )
add_executable(test_register src/classes/product.cpp  tests/test_register.cpp
 src/classes/human/human.cpp src/classes/human/employee.cpp src/classes/action.cpp
src/classes/errors.cpp src/classes/section.cpp src/classes/price.cpp src/classes/bill/invoice.cpp src/classes/bill/bill.cpp )
add_executable(test_price src/classes/price.cpp tests/test_price.cpp)
add_executable(test_bill tests/test_bill.cpp 
src/classes/bill/bill.cpp src/classes/bill/invoice.cpp 
src/classes/price.cpp src/classes/product.cpp src/classes/section.cpp 
src/classes/errors.cpp)
find_package(Catch2 3 REQUIRED)

target_link_libraries(test_human PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_products PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_register PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_price PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_bill PRIVATE Catch2::Catch2WithMain)
