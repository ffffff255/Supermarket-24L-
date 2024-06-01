#pragma once
#include "human/employee.hpp"
#include "output.hpp"
#include "register.hpp"
#include "product.hpp"

using ProductStock = std::vector<std::pair<std::shared_ptr<Product>, unsigned short>>;
using ClientIterator = std::vector<std::unique_ptr<Client<>>>::iterator;
using RegisterIterator = std::vector<Register>::iterator;
using EmployeeIterator = std::vector<std::unique_ptr<Employee>>::iterator;

class Supermarket
{
private:
    Output out;
    std::vector<Register> registers;
    std::vector<std::unique_ptr<Employee>> employees;
    std::unique_ptr<ProductStock> product_stock;
    std::vector<std::unique_ptr<Client<>>> roaming_clients;
    std::queue<std::unique_ptr<Client<>>> lost_souls;
    RegisterIterator get_least_popular_register();
    EmployeeIterator get_least_popular_assistant();
    void move_client_to_register(const RegisterIterator &reg, std::unique_ptr<Client<>> client);
    void move_client_to_assistant(const EmployeeIterator &assistant, std::unique_ptr<Client<>> client);

public:
    Supermarket(const uint8_t &total_registers, std::unique_ptr<ProductStock> products_ptr);
    void add_employee(std::unique_ptr<Employee> employee);
    void assign_tasks();
    void add_client(std::unique_ptr<Client<>> client) noexcept;
    void total_clients() const noexcept;
    void client_actions(RandomType &random_engine);
    void employee_reactions(RandomType &random_engine);
    void collect_bills();
};