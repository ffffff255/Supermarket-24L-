#include "employee.hpp"
#pragma once
class Assistant : public Employee
{
public:
    void handle_client(Client &client);
};