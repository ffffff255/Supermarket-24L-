#pragma once
#include "human/employee.hpp"
#include "output.hpp"
#include "register.hpp"
#include "product.hpp"

using ProductStock = std::vector<std::pair<std::shared_ptr<Product>, unsigned short>>;
template <typename T = uint_fast32_t>
using RegisterIterator = std::vector<std::shared_ptr<Register<T>>>::iterator;
using EmployeeIterator = std::vector<std::unique_ptr<Employee>>::iterator;

template <typename R = std::minstd_rand, typename T = uint_fast32_t>
class Supermarket
{
private:
    std::vector<std::shared_ptr<Register<T>>> registers_;
    std::shared_ptr<ProductStock> product_stock_;
    Output output_;
    std::vector<std::unique_ptr<Employee>> employees_;
    std::vector<std::unique_ptr<Client<T>>> roaming_clients_;
    std::shared_ptr<ClientQueue<T>> lost_souls_;
    RegisterIterator<T> get_least_popular_register_();
    void move_client_to_register_(std::unique_ptr<Client<T>> client);
    void move_client_to_help_queue_(std::unique_ptr<Client<T>> client);

public:
    Supermarket(const uint8_t &total_registers, std::unique_ptr<ProductStock> products_ptr, const Output &output);
    const std::vector<std::shared_ptr<Register<T>>> &registers() const noexcept;
    const std::shared_ptr<ProductStock> &product_stock() const noexcept;
    const std::shared_ptr<ClientQueue<T>> &help_queue() const noexcept;
    void add_employee(std::unique_ptr<Employee> employee);
    void assign_tasks();
    void add_client(std::unique_ptr<Client<T>> client) noexcept;
    unsigned short total_clients() const noexcept;
    void client_actions(R &random_engine);
    void commence_work();
    void collect_bills();
};
