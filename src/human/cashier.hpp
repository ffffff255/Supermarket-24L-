#include "employee.hpp"
#include <optional>
#pragma once
class Cashier : public Employee
{
public:
    using Employee::Employee;
    std::optional<std::shared_ptr<Product>> scan_product(std::shared_ptr<Client> client);
    // void handle_client(Client &client);
};