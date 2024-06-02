#pragma once
#include "../register.hpp"
#include "employee.hpp"

template <typename T = uint_fast32_t>
class Cashier : public Employee
{
private:
    std::shared_ptr<Register<T>> reg_;

public:
    Cashier(const std::string &name, const std::string &surname, const std::shared_ptr<Register<T>> &reg);
    void work(const std::optional<Output> &output) override;
};