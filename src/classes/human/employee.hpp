#pragma once
#include "human.hpp"
#include "../supermarket.fwd.hpp"

class Employee : public Human
{
public:
    Employee(const std::string &first_name, const std::string &last_name);
    virtual void work() = 0;
    virtual void assign_task(std::shared_ptr<Supermarket<>> supermarket);
    virtual ~Employee();
};
