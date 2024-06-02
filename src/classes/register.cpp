#include "./bill/invoice.hpp"
#include "./bill/receipt.hpp"
#include "errors.hpp"
#include "register.hpp"

// void Register::handle_client()
// {
//     if (!this->is_open())
//     {
//         // throw a custom error here
//         // cant handle a client in a closed register
//     }
//     if (!client_queue.empty())
//     {
//         auto client = std::move(client_queue.front());
//         if (!current_bill)
//         {
//             if (client->get_wants_invoice())
//             {
//                 current_bill = std::make_unique<Invoice>();
//             }
//             else
//             {
//                 current_bill = std::make_unique<Receipt>();
//             }
//         }
//         auto product = this->employee.value()->scan_product(client);
//         if (product)
//         {
//             current_bill.value()->add_product(std::move(product.value()));
//         }
//         else
//         {
//             // Done handling the client
//             // We can just give him the bill and let him go
//             this->bills.push_back(std::move(current_bill.value()));
//             current_bill.reset();
//             this->client_queue.pop();
//         }
//     }
// }

template <typename T>
const bool &Register<T>::is_open() const noexcept
{
    return this->open_;
}

template <typename T>
const std::vector<std::unique_ptr<Bill>> &Register<T>::bills() const noexcept
{
    return this->bills_;
}

template <typename T>
void Register<T>::join_queue(std::unique_ptr<Client<T>> client)
{
    if (client == nullptr)
        throw NullPtrError();
    this->queue_.push(client);
}

template <typename T>
unsigned short Register<T>::queue_len() const noexcept
{
    return this->queue_.size();
}

template <typename T>
void Register<T>::clear_bills() noexcept
{
    this->bills_.clear();
}
