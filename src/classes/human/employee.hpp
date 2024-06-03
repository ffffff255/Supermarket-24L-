#pragma once
#include <memory>
#include "../output.hpp"
#include "human.hpp"

class Employee : public Human
{
public:
    Employee(const std::string &name, const std::string &surname);
    virtual void work(const std::shared_ptr<Output> &output = nullptr) = 0;
    virtual ~Employee() = default;
};