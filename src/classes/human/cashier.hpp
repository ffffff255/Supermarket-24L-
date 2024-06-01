#pragma once
#include <optional>
#include "employee.hpp"

class Cashier : public Employee
{
public:
    Cashier(const std::string &name, const std::string &surname);
    void assign_task(const std::shared_ptr<void> &reg_ptr) override;
    void work() override;
};