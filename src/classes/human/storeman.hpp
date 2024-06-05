#pragma once
#include "../product.hpp"
#include "employee.hpp"

#define RESTOCK_TIME 3
#define RESTOCK_AMOUNT 5

// class for employees that replenish product stock
class Storeman : public Employee
{
private:
    std::shared_ptr<ProductStock> product_stock_;

public:
    Storeman(const std::string &name, const std::string &surname, const std::shared_ptr<ProductStock> &products);
    void work(const std::shared_ptr<Output> &output = nullptr) override;
    operator std::string() const noexcept;
};