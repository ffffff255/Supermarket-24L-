#pragma once
#include "employee.hpp"

class Assistant : public Employee
{
public:
    Assistant(const std::string &first_name, const std::string &last_name, const unsigned int &id);
    void assign_task(const std::shared_ptr<void> &clients_ptr) override;
    void work() override;
};