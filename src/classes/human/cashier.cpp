#include "cashier.hpp"

// std::optional<std::unique_ptr<Product>> Cashier::scan_product(const std::unique_ptr<Client> &client)
// {
//     std::cout << "I am a cashier\n";
//     if (!client->cart_empty())
//     {
//         auto product = client->remove_from_cart();
//         std::cout << product->get_name() << " " << product->get_brutto_price() << "\n";
//         return product;
//     }
//     std::cout << "Handing bill\n";
//     return {};
// }

template <typename T>
Cashier<T>::Cashier(const std::string &name, const std::string &surname, const std::shared_ptr<Register<T>> &reg) : Employee(name, surname)
{
    Human::validate_pointer_(reg);
    this->reg_ = reg;
}