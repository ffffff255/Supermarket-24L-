#include "supermarket.hpp"
// TODO write a proper constructor, this is all for tests
Supermarket::Supermarket(const unsigned int &total_registers, const unsigned int &open_registers)
{

    if (total_registers < open_registers)
    {
        // TODO make custom error for this
        throw std::invalid_argument("Can't have more open registers than total registers");
    }
    // TODO write a better constructor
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
    this->registers[0]->add_client(client);
}
void Supermarket::handle_registers()
{
    // TODO write the actual handler
    this->registers[0]->handle_client();
}
