#include <iostream>
#include <algorithm>
#include <format>
#include "human/assistant.hpp"
#include "product.hpp"
#include "errors.hpp"
#include "supermarket.hpp"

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
    for (auto it = roaming_clients_.begin(); it != roaming_clients_.end(); it++)
    {
        ;
        switch ((*it)->pick_action(random_engine)) // TODO: replace cout with Output
        {
        case Action::CheckPrice:
            // Check price of what exactly?
            std::cout << std::format("Client: {} {} has checked price\n", (*it)->get_first_name(), (*it)->get_last_name());
            break;
        case Action::AskQuestion:
            std::cout << std::format("Client: {} {} has gone to the helpdesk to ask question\n", (*it)->get_first_name(), (*it)->get_last_name());
            // Add client to helpdesk
            this->move_client_to_helpdesk(this->get_least_popular_helpdesk(), std::move((*it)), it);
            break;
        // case Action::GoToRegister:
        //     std::cout << std::format("Client: {} {} has gone to the register\n", (*it)->get_first_name(), (*it)->get_last_name());
        //     this->move_client_to_register(this->get_least_popular_register(), std::move((*it)), it);
        //     break;
        case Action::GoToLocation:
            // everything was done in the function already
            // change the way we display where the client went
            std::cout << std::format("Client: {} {} has gone to ", (*it)->get_first_name(), (*it)->get_last_name()) << (*it)->get_location() << " section\n";
            break;
        case Action::PickProduct:
            // TODO write the actual logic for this
            (*it)->add_to_cart(std::make_unique<Product>(Product("A universal product for everything", 1000)));
            std::cout << std::format("Client: {} {} has put {} in their cart\n", (*it)->get_first_name(), (*it)->get_last_name(), (*it)->get_cart().back()->get_name());
            break;
            // case Action::Wait:
            //     std::cout << std::format("Client: {} {} waited \n", (*it)->get_first_name(), (*it)->get_last_name());
            //     break;
            // case Action::EnterMarket:
            //     // There is no way this should happen
            //     std::cout << std::format("Client: {} {} walked in \n", (*it)->get_first_name(), (*it)->get_last_name());
            //     break;
        }
    }
}
template <typename R, typename T>
void Supermarket<R, T>::assign_tasks() {}