#include "employee.hpp"
#include <optional>
#pragma once
class Cashier : public Employee
{
public:
    Cashier(const std::string &first_name, const std::string &last_name, const unsigned int &id);
    std::optional<std::shared_ptr<Product>> scan_product(std::shared_ptr<Client> client);
    // void handle_client(Client &client);
};