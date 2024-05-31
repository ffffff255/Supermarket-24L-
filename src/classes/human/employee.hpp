#pragma once
#include "client.hpp"

class Employee : public Human
{
public:
    Employee(const std::string &first_name, const std::string &last_name);
    virtual void assign_task(const std::shared_ptr<void> &task_ptr) = 0;
    virtual void work() = 0;
    virtual ~Employee() = default;
};