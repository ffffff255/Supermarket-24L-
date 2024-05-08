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
        throw HelpdeskAmountError("Can't have more open registers than total registers");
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
    for (unsigned int i = 0; i < total_helpdesks; i++)
    {
        auto helpdesk = HelpDesk();
        this->helpdesks.push_back(std::make_unique<HelpDesk>(std::move(helpdesk)));
    }
    for (unsigned int i = 0; i < open_helpdesks; i++)
    {
        auto assistant = Assistant("John", "Cashier", i);
        this->helpdesks[i]->assign_assistant(assistant);
    }
}
void Supermarket::handle_registers()
{
    for (auto cash_register : registers)
    {
        if (cash_register->is_open())
        {
            cash_register->handle_client();
        }
    }
}
void Supermarket::handle_helpdesks()
{
    for (auto desk : helpdesks)
    {
        if (desk->is_open())
        {
            auto client = desk->answer_question();
            if (client)
            {
                roaming_clients.push_back(client.value());
            }
        }
    }
}

std::shared_ptr<Register> Supermarket::get_least_popular_register()
{
    auto cmp = [](std::shared_ptr<Register> &register1, std::shared_ptr<Register> &register2)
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
    std::vector<std::shared_ptr<Register>>::iterator min_element = std::min_element(registers.begin(), registers.end(), cmp);
    return *min_element;
}
std::shared_ptr<HelpDesk> Supermarket::get_least_popular_helpdesk()
{
    auto cmp = [](std::shared_ptr<HelpDesk> &helpdesk1, std::shared_ptr<HelpDesk> &helpdesk2)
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
    std::vector<std::shared_ptr<HelpDesk>>::iterator min_element = std::min_element(helpdesks.begin(), helpdesks.end(), cmp);
    return *min_element;
}

void Supermarket::collect_bills()
{
    std::vector<std::shared_ptr<Bill>> bills;
    for (auto cash_register : registers)
    {
        bills.insert(bills.end(), cash_register->bills.begin(), cash_register->bills.end());
        cash_register->bills.clear();
    }
    unsigned int sum = 0;
    for (auto bill : bills)
    {
        sum += bill->calculate_brutto_sum();
    }
    std::cout << "Total money made: " << sum / 100 << "." << sum % 100 << "\n";
}

void Supermarket::add_client(std::shared_ptr<Client> client)
{
    this->roaming_clients.push_back(client);
}
void Supermarket::move_client_to_service_point(std::shared_ptr<CustomerServicePoint> csp, std::shared_ptr<Client> client, ClientIterator &client_it)
{
    csp->add_client(client);
    auto iter = std::remove_if(roaming_clients.begin(), roaming_clients.end(), [&](std::shared_ptr<Client> remove_candidate)
                               { return *remove_candidate == *client; });
    roaming_clients.erase(iter, roaming_clients.end());
    client_it--;
}
void Supermarket::handle_roaming_clients(RandomType &random_engine)
{
    for (auto it = roaming_clients.begin(); it != roaming_clients.end(); it++)
    {
        auto client = *it;
        switch (client->pick_action(random_engine))
        {
        case Action::CheckPrice:
            // Check price of what exactly?
            std::cout << std::format("Client: {} {} has checked price\n", client->get_first_name(), client->get_last_name());
            break;
        case Action::AskQuestion:
            std::cout << std::format("Client: {} {} has gone to the helpdesk to ask question\n", client->get_first_name(), client->get_last_name());
            // Add client to helpdesk
            this->move_client_to_service_point(this->get_least_popular_helpdesk(), client, it);
            break;
        case Action::GoToRegister:
            std::cout << std::format("Client: {} {} has gone to the register\n", client->get_first_name(), client->get_last_name());
            this->move_client_to_service_point(this->get_least_popular_register(), client, it);
            break;
        case Action::GoToLocation:
            // everything was done in the function already
            // change the way we display where the client went
            std::cout << std::format("Client: {} {} has gone to ", client->get_first_name(), client->get_last_name()) << client->get_location() << " section\n";
            break;
        case Action::PickProduct:
            // TODO write the actual logic for this
            client->add_to_cart(std::make_shared<Product>(Product("A universal product for everything", 1000)));
            std::cout << std::format("Client: {} {} has put {} in their cart\n", client->get_first_name(), client->get_last_name(), client->get_cart().back()->get_name());
            break;
        case Action::Wait:
            std::cout << std::format("Client: {} {} waited \n", client->get_first_name(), client->get_last_name());
            break;
        case Action::EnterMarket:
            // There is no way this should happen
            std::cout << std::format("Client: {} {} walked in \n", client->get_first_name(), client->get_last_name());
            break;
        }
    }
}