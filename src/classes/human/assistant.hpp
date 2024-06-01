#pragma once
#include "employee.hpp"

class Assistant : public Employee
{
public:
    Assistant(const std::string &name, const std::string &surname);
    void assign_task(const std::shared_ptr<void> &clients_ptr) override;
    void work() override;
};