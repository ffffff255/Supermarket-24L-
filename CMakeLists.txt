cmake_minimum_required(VERSION 3.12)
SET(GCC_COMPILE_FLAGS "-Wall -Werror -Wpedantic -std=c++20 -g")
SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} ${GCC_COMPILE_FLAGS}")
project(SupermarketSimulation)

add_executable(simulation src/main.cpp 
src/classes/actions/cashier_action.cpp src/classes/actions/client_action.cpp
src/classes/human/employee.cpp src/classes/human/human.cpp src/classes/human/storeman.cpp
src/classes/receipt/invoice.cpp src/classes/receipt/receipt.cpp
src/classes/errors.cpp src/classes/output.cpp src/classes/price.cpp
src/classes/product.cpp src/classes/section.cpp src/classes/vat.cpp)
add_executable(test_human tests/human/test_assistant.cpp tests/human/test_cashier.cpp tests/human/test_client.cpp tests/human/test_human.cpp tests/human/test_storeman.cpp
src/classes/human/human.cpp src/classes/human/employee.cpp src/classes/product.cpp src/classes/vat.cpp
src/classes/actions/client_action.cpp src/classes/actions/cashier_action.cpp src/classes/errors.cpp src/classes/human/storeman.cpp
src/classes/errors.cpp src/classes/section.cpp src/classes/price.cpp src/classes/receipt/invoice.cpp src/classes/receipt/receipt.cpp )
add_executable(test_products tests/test_product.cpp
src/classes/product.cpp src/classes/vat.cpp src/classes/actions/client_action.cpp
src/classes/errors.cpp src/classes/section.cpp src/classes/price.cpp src/classes/receipt/invoice.cpp src/classes/receipt/receipt.cpp )
add_executable(test_register tests/test_register.cpp
src/classes/product.cpp src/classes/vat.cpp src/classes/human/human.cpp src/classes/human/employee.cpp src/classes/actions/client_action.cpp
src/classes/errors.cpp src/classes/section.cpp src/classes/price.cpp src/classes/receipt/invoice.cpp src/classes/receipt/receipt.cpp )
add_executable(test_price src/classes/price.cpp tests/test_price.cpp)
add_executable(test_receipt tests/test_receipt.cpp 
src/classes/receipt/receipt.cpp src/classes/receipt/invoice.cpp 
src/classes/price.cpp src/classes/product.cpp src/classes/vat.cpp src/classes/section.cpp 
src/classes/errors.cpp)
add_executable(test_supermarket tests/test_supermarket.cpp
src/classes/human/human.cpp src/classes/human/employee.cpp
src/classes/human/storeman.cpp
src/classes/product.cpp src/classes/vat.cpp
src/classes/actions/client_action.cpp
src/classes/actions/cashier_action.cpp
src/classes/receipt/receipt.cpp src/classes/receipt/invoice.cpp
src/classes/price.cpp
src/classes/section.cpp
src/classes/output.cpp
src/classes/errors.cpp)
add_executable(test_simulation tests/test_simulation.cpp
src/classes/human/human.cpp src/classes/human/employee.cpp
src/classes/human/storeman.cpp
src/classes/product.cpp src/classes/vat.cpp
src/classes/actions/client_action.cpp
src/classes/actions/cashier_action.cpp
src/classes/receipt/receipt.cpp src/classes/receipt/invoice.cpp
src/classes/simulation.hpp
src/classes/price.cpp
src/classes/section.cpp
src/classes/output.cpp
src/classes/errors.cpp)
add_executable(test_config_reader tests/test_config_reader.cpp
src/classes/config_reader.hpp
src/classes/human/human.cpp src/classes/human/employee.cpp
src/classes/human/storeman.cpp
src/classes/product.cpp src/classes/vat.cpp
src/classes/actions/client_action.cpp
src/classes/actions/cashier_action.cpp
src/classes/receipt/receipt.cpp src/classes/receipt/invoice.cpp
src/classes/simulation.hpp
src/classes/price.cpp
src/classes/section.cpp
src/classes/output.cpp
src/classes/errors.cpp)
find_package(Catch2 3 REQUIRED)

target_link_libraries(test_human PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_products PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_register PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_price PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_receipt PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_supermarket PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_simulation PRIVATE Catch2::Catch2WithMain)
target_link_libraries(test_config_reader PRIVATE Catch2::Catch2WithMain)
