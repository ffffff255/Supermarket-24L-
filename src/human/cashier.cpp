#include "cashier.hpp"
#include <iostream>
void Cashier::handle_client(Client &client)
{
    auto product = client.remove_from_cart();
    std::cout << product->get_name() << " " << product->get_vat_ammount() << "\n";
    std::cout << "I  am a cashier\n";
}