#include "employee.hpp"
#pragma once
class Cashier : public Employee
{
public:
    using Employee::Employee;
    void handle_client(Client &client);
};