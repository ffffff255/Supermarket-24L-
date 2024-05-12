#include "register.hpp"
#include "../bill/invoice.hpp"
#include "../bill/receipt.hpp"

void Register::assign_cashier(const Cashier &cashier) noexcept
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
        auto client = std::move(client_queue.front());
        if (!current_bill)
        {
            if (client->get_wants_invoice())
            {
                current_bill = std::make_unique<Invoice>();
            }
            else
            {
                current_bill = std::make_unique<Receipt>();
            }
        }
        auto product = this->employee.value()->scan_product(client);
        if (product)
        {
            current_bill.value()->add_product(std::move(product.value()));
        }
        else
        {
            // Done handling the client
            // We can just give him the bill and let him go
            this->bills.push_back(std::move(current_bill.value()));
            current_bill.reset();
            this->client_queue.pop();
        }
    }
}

Register::Register() noexcept : CustomerServicePoint{} {}