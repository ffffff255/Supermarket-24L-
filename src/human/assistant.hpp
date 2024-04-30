#include "employee.hpp"
#pragma once
class Assistant : public Employee
{
public:
    using Employee::Employee;
    bool handle_client(Client &client);
};