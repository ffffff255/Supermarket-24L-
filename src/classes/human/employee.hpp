#pragma once
#include <optional>
#include "../output.hpp"
#include "human.hpp"

class Employee : public Human
{
public:
    Employee(const std::string &first_name, const std::string &last_name);
    virtual void work(const std::optional<Output> &output) = 0;
    virtual ~Employee() = default;
};