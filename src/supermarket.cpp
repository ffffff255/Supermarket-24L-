#include "supermarket.hpp"
#include "iostream"
#include "product/hygiene_product.hpp"
#include "human/assistant.hpp"
#include "errors.hpp"
#include <algorithm>
#include <format>

// TODO write a proper constructor, this is all for tests
Supermarket::Supermarket(const unsigned int &total_registers, const unsigned int &open_registers, const unsigned int &total_helpdesks, const unsigned int &open_helpdesks)
{

    if (total_registers < open_registers)
    {
        // TODO make custom error for this
        throw RegisterAmountError("Can't have more open registers than total registers");
    }
    if (total_helpdesks < open_helpdesks)
    {
        // TODO make custom error for this
        throw HelpdeskAmountError("Can't have more open helpdesks than total helpdesks");
    }
    for (unsigned int i = 0; i != total_registers; i++)
    {
        this->registers.push_back(std::move(std::make_unique<Register>()));
    }
    for (unsigned int i = 0; i < open_registers; i++)
    {
        this->registers[i]->assign_cashier(std::make_unique<Cashier>("John", "Cashier", i));
    }
    for (unsigned int i = 0; i < total_helpdesks; i++)
    {
        this->helpdesks.push_back(std::move(std::make_unique<HelpDesk>()));
    }
    for (unsigned int i = 0; i < open_helpdesks; i++)
    {
        this->helpdesks[i]->assign_assistant(std::make_unique<Assistant>("John", "Assistant", i));
    }
}

void Supermarket::handle_registers()
{
    for (auto &cash_register : registers)
    {
        if (cash_register->is_open())
        {
            cash_register->handle_client();
        }
    }
}
void Supermarket::handle_helpdesks()
{
    for (auto &desk : helpdesks)
    {
        if (desk->is_open())
        {
            auto client = desk->answer_question();
            if (client)
            {
                roaming_clients.push_back(std::move(client.value()));
            }
        }
    }
}

std::vector<std::unique_ptr<Register>>::iterator Supermarket::get_least_popular_register()
{
    auto cmp = [](const std::unique_ptr<Register> &register1, const std::unique_ptr<Register> &register2)
    {
        if (!register1->is_open())
        {
            return false;
        }
        if (!register2->is_open())
        {
            return true;
        }
        return register1->queue_length() < register2->queue_length();
    };
    return std::min_element(registers.begin(), registers.end(), cmp);
}

std::vector<std::unique_ptr<HelpDesk>>::iterator Supermarket::get_least_popular_helpdesk()
{
    auto cmp = [](const std::unique_ptr<HelpDesk> &helpdesk1, const std::unique_ptr<HelpDesk> &helpdesk2)
    {
        if (!helpdesk1->is_open())
        {
            return false;
        }
        if (!helpdesk2->is_open())
        {
            return true;
        }
        return helpdesk1->queue_length() < helpdesk2->queue_length();
    };
    return std::min_element(helpdesks.begin(), helpdesks.end(), cmp);
}

void Supermarket::collect_bills()
{
    std::vector<std::unique_ptr<Bill>> bills;
    for (auto &cash_register : registers)
    {
        for (auto &bill : cash_register->bills)
        {
            bills.push_back(std::move(bill));
        }
        cash_register->bills.clear();
    }
    unsigned int sum = 0;
    for (auto &bill : bills)
    {
        sum += bill->calculate_brutto_sum();
    }
    std::cout << "Total money made: " << sum / 100 << "." << sum % 100 << "\n";
}

void Supermarket::add_client(std::unique_ptr<Client> client) noexcept
{
    this->roaming_clients.push_back(std::move(client));
}

void Supermarket::move_client_to_register(const std::vector<std::unique_ptr<Register>>::iterator &reg, std::unique_ptr<Client> client, ClientIterator &client_it)
{
    (*reg)->add_client(std::move(client));
    std::erase(roaming_clients, nullptr);
    --client_it;
}

void Supermarket::move_client_to_helpdesk(const std::vector<std::unique_ptr<HelpDesk>>::iterator &desk, std::unique_ptr<Client> client, ClientIterator &client_it)
{
    (*desk)->add_client(std::move(client));
    std::erase(roaming_clients, nullptr);
    --client_it;
}

void Supermarket::handle_roaming_clients(RandomType &random_engine)
{
    for (auto it = roaming_clients.begin(); it != roaming_clients.end(); it++)
    {;
        switch ((*it)->pick_action(random_engine))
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
        case Action::GoToRegister:
            std::cout << std::format("Client: {} {} has gone to the register\n", (*it)->get_first_name(), (*it)->get_last_name());
            this->move_client_to_register(this->get_least_popular_register(), std::move((*it)), it);
            break;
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
        case Action::Wait:
            std::cout << std::format("Client: {} {} waited \n", (*it)->get_first_name(), (*it)->get_last_name());
            break;
        case Action::EnterMarket:
            // There is no way this should happen
            std::cout << std::format("Client: {} {} walked in \n", (*it)->get_first_name(), (*it)->get_last_name());
            break;
        }
    }
}