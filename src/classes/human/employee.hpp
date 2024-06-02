#pragma once
#include <queue>
#include "client.hpp"

template <typename T = uint_fast32_t>
using ClientQueue = std::queue<std::unique_ptr<Client<T>>>;

class Employee : public Human
{
public:
    Employee(const std::string &first_name, const std::string &last_name);
    virtual void work() = 0;
    virtual ~Employee() = default;
};