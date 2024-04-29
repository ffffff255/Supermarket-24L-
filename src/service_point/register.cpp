#include "register.hpp"
#include "../bill/invoice.hpp"
#include "../bill/receipt.hpp"
void Register::assign_cashier(const Cashier &cashier)
{
    this->employee = std::make_unique<Cashier>(cashier);
    this->cashier = std::make_unique<Cashier>(cashier);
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
        if (!current_bill)
        {
            if (client->get_wants_invoice())
            {
                current_bill = std::make_shared<Invoice>(Invoice());
            }
            else
            {
                current_bill = std::make_shared<Receipt>(Receipt());
            }
            auto product = this->cashier.value()->scan_product(client);
            if (product)
            {
                current_bill.value()->add_product(product.value());
            }
            else
            {
                // Done handling the client
                // We can just give him the bill and let him go
                this->bills.push_back(current_bill.value());
                current_bill.reset();
                this->client_queue.pop();
            }
        }
    }
}
Register::Register()
{
    this->employee = std::nullopt;
}