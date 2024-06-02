#include <iostream>
#include <algorithm>
#include <format>
#include "human/assistant.hpp"
#include "product.hpp"
#include "errors.hpp"
#include "supermarket.hpp"

template <typename R, typename T>
ProductStock::iterator Supermarket<R, T>::find_product_entry_(const std::shared_ptr<Product> &product) const
{
    auto it{std::find_if(this->product_stock_->begin(), this->product_stock_->end(), [&](const ProductEntry &entry)
                         { return entry.first == product; })};
    if (it == this->product_stock_->end())
        throw ProductNotFoundError(*product);
    return it;
}

template <typename R, typename T>
RegisterIterator<T> Supermarket<R, T>::get_least_popular_register_()
{
    auto cmp = [](const std::unique_ptr<Register<T>> &register1, const std::unique_ptr<Register<T>> &register2)
    {
        if (!register1->is_open())
        {
            return false;
        }
        if (!register2->is_open())
        {
            return true;
        }
        return register1->queue_len() < register2->queue_len();
    };
    return std::min_element(this->registers_.begin(), this->registers_.end(), cmp);
}

// void Supermarket::collect_bills()
// {
//     std::vector<std::unique_ptr<Bill>> bills;
//     for (auto &cash_register : registers)
//     {
//         for (auto &bill : cash_register->bills)
//         {
//             bills.push_back(std::move(bill));
//         }
//         cash_register->bills.clear();
//     }
//     unsigned int sum = 0;
//     for (auto &bill : bills)
//     {
//         sum += bill->calculate_brutto_sum();
//     }
//     std::cout << "Total money made: " << sum / 100 << "." << sum % 100 << "\n";
// }

template <typename R, typename T>
Supermarket<R, T>::Supermarket(uint8_t total_registers, std::unique_ptr<ProductStock> products_ptr, const std::string &output_filepath) : output_{output_filepath}
{
    if (products_ptr->empty())
        throw EmptyProductStockError();
    for (const ProductEntry &entry : *products_ptr)
        if (entry.first == nullptr)
            throw NullPtrError("The supermarket product stock contains null entries");
    this->product_stock_ = products_ptr;
    while (total_registers != 0)
    {
        this->registers_.push_back(std::make_shared<Register<T>>());
        --total_registers;
    }
}

template <typename R, typename T>
const std::vector<std::shared_ptr<Register<T>>> &Supermarket<R, T>::registers() const noexcept
{
    return this->registers_;
}

template <typename R, typename T>
const std::shared_ptr<ProductStock> &Supermarket<R, T>::product_stock() const noexcept
{
    return this->product_stock_;
}

template <typename R, typename T>
const std::shared_ptr<ClientQueue<T>> &Supermarket<R, T>::help_queue() const noexcept
{
    return this->lost_souls_;
}

template <typename R, typename T>
void Supermarket<R, T>::add_employee(std::unique_ptr<Employee> employee)
{
    this->employees_.push_back(std::move(employee));
}

template <typename R, typename T>
void Supermarket<R, T>::add_client(std::unique_ptr<Client<T>> client) noexcept
{
    this->roaming_clients_.push_back(std::move(client));
}

template <typename R, typename T>
unsigned short Supermarket<R, T>::total_clients() const noexcept
{
    unsigned short sum{this->roaming_clients_.size() + this->lost_souls_->size()};
    for (const std::shared_ptr<Register<T>> &reg : this->registers_)
    {
        sum += reg->queue_len();
    }
    return sum;
}

// template <typename R, typename T>
// void Supermarket<R, T>::move_client_to_register_(std::unique_ptr<Client<T>> client)
// {
//     (*reg)->add_client(std::move(client));
//     std::erase(roaming_clients, nullptr);
//     --client_it;
// }

template <typename R, typename T>
void Supermarket<R, T>::client_actions(R &random_engine)
{
    for (const std::unique_ptr<Client<T>> &client : this->roaming_clients_)
    {
        client->pick_action(random_engine());
        switch (client->current_action())
        {
        case Action::PickProduct:
            if (client->action_completed())
            {
                client->pick_desired_product(this->random_product());
                this->output_ << std::format("{} wants to buy {}", *client, *(client->desired_product()));
            }
            else
                this->output_ << std::format("{} is deciding what they want to buy", *client);
            break;
        case Action::AskQuestion:
            if (client->action_completed())
            {
                this->output_ << std::format("{} approached an assistant, seeking help", *client);
                this->lost_souls_->push_back(std::move(client));
            }
            else
                this->output_ << std::format("{} seems lost and is looking for help", *client);
            break;
        case Action::GoToLocation:
            if (client->action_completed())
            {
                client->go_to(client->desired_product()->section());
                this->output_ << std::format("{} is now in the {} section", *client, client->current_location());
            }
            else
                this->output_ << std::format("{} is going to the {} section", *client, client->desired_product()->section());
        case Action::CheckPrice:
            if (client->action_completed())
                this->output_ << std::format("{} checked the price of {}", *client, *(client->desired_product()));
            else
                this->output_ << std::format("{} is looking for the price of {}", *client, *(client->desired_product()));
        case Action::AddToCart:
            if (client->action_completed())
            {
                ProductStock::iterator entry_it = this->find_product_entry_(client->desired_product());
                if (entry_it->second == 0)
                    this->output_ << std::format("{} wanted to add {} to their cart, but the stock's empty!", *client, *(client->desired_product()));
                else
                {
                    --(entry_it->second);
                    client->add_to_cart(entry_it->first);
                }
            }
        case Action::Leave:
            if (client->cart_empty())
            {
                this->output_ << std::format("{} left without buying anything!", *client);
                ~client;
            }
            else if (client->action_completed())
            {
                this->output_ << std::format("{} reached the cash registers", *client);
                this->get_least_popular_register_()->join_queue(std::move(client));
            }
        default:
            break;
        }
    }
    std::erase(this->roaming_clients_, nullptr);
}

template <typename R, typename T>
std::shared_ptr<Product> Supermarket<R, T>::random_product(R &random_engine) const noexcept
{
    return this->product_stock_->at(random_engine() % this->product_stock_->size()).first;
}
