#include "cashier.hpp"
#include <iostream>
#include <optional>
std::optional<std::shared_ptr<Product>> Cashier::scan_product(std::shared_ptr<Client> client)
{
    std::cout << "I  am a cashier\n";
    if (!client->is_cart_empty())
    {
        auto product = client->remove_from_cart();
        std::cout << product->get_name() << " " << product->get_brutto_price() << "\n";
        return product;
    }
    std::cout << "Handing bill\n";
    return std::nullopt;
}
Cashier::Cashier(const std::string &first_name, const std::string &last_name, const unsigned int &id) : Employee{first_name, last_name, id} {}