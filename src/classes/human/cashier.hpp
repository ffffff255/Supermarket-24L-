#pragma once
#include <optional>
#include "employee.hpp"

class Cashier : public Employee
{
public:
    Cashier(const std::string &first_name, const std::string &last_name, const unsigned int &id);
    void assign_task(const std::shared_ptr<void> &reg_ptr) override;
    void work() override;
};