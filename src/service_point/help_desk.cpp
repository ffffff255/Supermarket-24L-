#include "help_desk.hpp"

HelpDesk::HelpDesk() {}
std::optional<std::shared_ptr<Client>> HelpDesk::answer_question()
{
    // TODO implement support for longer questions ( that take more than 1 simulation tick )
    if (!client_queue.empty())
    {
        auto client = client_queue.front();
        std::cout << "Client: " << client->get_first_name() << " " << client->get_last_name() << " asked a question\n";
        client_queue.pop();
        client->set_location(Location::Drinks);
        return client;
    }
    return std::nullopt;
}
void HelpDesk::assign_assistant(const Assistant &assistant)
{
    this->employee = std::make_shared<Assistant>(assistant);
}
void HelpDesk::handle_client() {}