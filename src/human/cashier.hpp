#include "employee.hpp"
#include <optional>
#pragma once
class Cashier : public Employee
{
public:
    Cashier(const std::string &first_name, const std::string &last_name, const unsigned int &id);
    std::optional<std::unique_ptr<Product>> scan_product(const std::unique_ptr<Client> &client);
    // void handle_client(Client &client);
};