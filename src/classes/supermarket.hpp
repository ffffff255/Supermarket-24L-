#pragma once
#include "human/employee.hpp"
#include "output.hpp"
#include "register.hpp"
#include "product.hpp"

using ProductEntry = std::pair<std::shared_ptr<Product>, unsigned short>;
using ProductStock = std::vector<ProductEntry>;
template <typename T = uint_fast32_t>
using RegisterIterator = std::vector<std::shared_ptr<Register<T>>>::iterator;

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
    ProductStock::iterator find_product_entry_(const std::shared_ptr<Product> &product) const;
    RegisterIterator<T> get_least_popular_register_();

public:
    Supermarket(uint8_t total_registers, std::unique_ptr<ProductStock> products_ptr, const std::string &output_filepath);
    const std::vector<std::shared_ptr<Register<T>>> &registers() const noexcept;
    const std::shared_ptr<ProductStock> &product_stock() const noexcept;
    const std::shared_ptr<ClientQueue<T>> &help_queue() const noexcept;
    void add_employee(std::unique_ptr<Employee> employee);
    void add_client(std::unique_ptr<Client<T>> client) noexcept;
    unsigned short total_clients() const noexcept;
    void client_actions(R &random_engine);
    std::shared_ptr<Product> random_product(R &random_engine) const noexcept;
    void commence_work();
    void collect_bills();
};
