#include "employee.hpp"
#pragma once

class Assistant : public Employee
{
public:
    Assistant(const std::string &first_name, const std::string &last_name, const unsigned int &id);
    bool handle_client(Client &client);
};