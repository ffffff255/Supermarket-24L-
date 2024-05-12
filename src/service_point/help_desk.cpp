#include "help_desk.hpp"

HelpDesk::HelpDesk() noexcept : CustomerServicePoint{} {}

std::optional<std::unique_ptr<Client>> HelpDesk::answer_question()
{
    // TODO implement support for longer questions ( that take more than 1 simulation tick )
    if (!client_queue.empty())
    {
        auto client = std::move(client_queue.front());
        std::cout << "Client: " << client->get_first_name() << " " << client->get_last_name() << " asked a question\n";
        client_queue.pop();
        client->set_location(Location::Drinks);
        return client;
    }
    return {};
}

void HelpDesk::assign_assistant(const Assistant &assistant)
{
    this->employee = std::make_unique<Assistant>(assistant);
}

void HelpDesk::handle_client() {}