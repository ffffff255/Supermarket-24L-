#include "register.hpp"
void Register::assign_cashier(const Cashier &cashier)
{
    this->employee = std::make_unique<Cashier>(cashier);
}
void Register::handle_client()
{
    if (!this->is_open())
    {
        // throw a custom error here
        // cant handle a client in a closed register
    }
    if (!client_queue.empty())
    {
        std::shared_ptr<Client> client = client_queue.front();

        this->employee.value()->handle_client(*client);
    }
}
Register::Register()
{
    this->employee = std::nullopt;
}