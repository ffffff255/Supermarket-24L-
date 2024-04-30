#include "supermarket.hpp"
#include "iostream"
#include "product/hygiene_product.hpp"
#include "human/assistant.hpp"
#include <algorithm>
// TODO write a proper constructor, this is all for tests
Supermarket::Supermarket(const unsigned int &total_registers, const unsigned int &open_registers, const unsigned int &total_helpdesks, const unsigned int &open_helpdesks)
{

    if (total_registers < open_registers)
    {
        // TODO make custom error for this
        throw std::invalid_argument("Can't have more open registers than total registers");
    }
    if (total_helpdesks < open_helpdesks)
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