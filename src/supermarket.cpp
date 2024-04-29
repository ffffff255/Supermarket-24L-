#include "supermarket.hpp"
#include "iostream"
#include "product/hygiene_product.hpp"
// TODO write a proper constructor, this is all for tests
Supermarket::Supermarket(const unsigned int &total_registers, const unsigned int &open_registers)
{

    if (total_registers < open_registers)
    {
        // TODO make custom error for this
        throw std::invalid_argument("Can't have more open registers than total registers");
    }
    for (unsigned int i = 0; i < total_registers; i++)
    {
        auto cash_register = Register();
        this->registers.push_back(std::make_unique<Register>(std::move(cash_register)));
    }
    for (unsigned int i = 0; i < open_registers; i++)
    {
        auto cashier = Cashier("John", "Cashier", i);
        this->registers[i]->assign_cashier(cashier);
    }
    Client client = Client("Jonh", "Client", 135);
    client.add_to_cart(std::make_shared<HygieneProduct>(HygieneProduct("Product1", 100)));
    this->registers[0]->add_client(client);
}
void Supermarket::handle_registers()
{
    // for (unsigned int i = 0; i < 3; i++)
    // {
    //     auto cashier = Cashier("John", "Cashier", i);
    //     this->registers[i]->assign_cashier(cashier);
    //     std::cout << registers[i]->is_open() << "\n";
    // }
    for (auto &&cash_register : registers)
    {
        // std::cout << cash_register->is_open() << "\n";
        if (cash_register->is_open())
        {
            cash_register->handle_client();
        }
    }
}
