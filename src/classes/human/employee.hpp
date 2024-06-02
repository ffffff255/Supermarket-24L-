#pragma once
#include "human.hpp"

class Employee : public Human
{
public:
    Employee(const std::string &first_name, const std::string &last_name);
    virtual void work() = 0;
    virtual ~Employee() = default;
};