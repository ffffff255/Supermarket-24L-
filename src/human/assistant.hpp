#include "employee.hpp"
#pragma once
class Assistant : public Employee
{
public:
    bool handle_client(Client &client);
};