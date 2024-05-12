#include "human.hpp"
#include "client.hpp"
#pragma once

class Employee : public Human
{
public:
    Employee(const std::string &first_name, const std::string &last_name, const unsigned int &id);
    // virtual bool handle_client(Client &client);
    virtual ~Employee() = default;
};