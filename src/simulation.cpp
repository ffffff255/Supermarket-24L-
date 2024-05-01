#include "simulation.hpp"
#include <format>
#include <algorithm>

void Simulation::load_config(const std::string &config_filepath) {}

Simulation::Simulation(const std::string &config_filepath) : random_engine{std::minstd_rand(0)}
{
    this->supermarket = std::make_unique<Supermarket>(Supermarket(2, 2, 2, 2));
    this->current_tick = 0;
    // TODO actually load some config
    load_config(config_filepath);
    this->tick_ammount = 100;
}
// Change 0 to force actual randomness
Simulation::Simulation() : random_engine{std::minstd_rand(0)}
{
    this->supermarket = std::make_unique<Supermarket>(Supermarket(3, 2, 3, 2));
    this->current_tick = 0;
    this->tick_ammount = 100;
}
void Simulation::handle_clients()
{
    for (auto it = clients.begin(); it != clients.end(); it++)
    {
        auto client = *it;
        auto action = client->pick_action(random_engine);
        if (action == Action::Wait)
        {
            std::cout << std::format("Client: {} {} waited \n", client->get_first_name(), client->get_last_name());
        }
        else if (action == Action::EnterMarket)
        {
            client->set_location(Location::Snacks);
            this->supermarket->add_client(client);
            auto iter = std::remove_if(clients.begin(), clients.end(), [&](std::shared_ptr<Client> remove_candidate)
                                       { return *remove_candidate == *client; });
            clients.erase(iter, clients.end());
            it--;
            std::cout << std::format("Client: {} {} walked in \n", client->get_first_name(), client->get_last_name());
        }
        // Switch case errors out if you don't write everything and it does not make sense here
        // switch (client->pick_action(random_engine))
        // {
        // case Action::Wait:
        //     break;

        // case Action::EnterMarket:
        //     this->supermarket->add_client(client);
        //     auto it = std::remove_if(clients.begin(), clients.end(), [&](std::shared_ptr<Client> remove_candidate)
        //                              { return *remove_candidate == *client; });
        //     clients.erase(it, clients.end());
        //     std::cout << std::format("Client: {} {} walked in \n", client->get_first_name(), client->get_last_name());
        //     break;
        // default:
        //     break;
        // }
    }
}
void Simulation::run()
{
    clients.push_back(std::make_shared<Client>(Client("John", "1", 1)));
    clients.push_back(std::make_shared<Client>(Client("John", "2", 2)));
    clients.push_back(std::make_shared<Client>(Client("John", "3", 3)));
    clients.push_back(std::make_shared<Client>(Client("John", "4", 4)));
    clients.push_back(std::make_shared<Client>(Client("John", "5", 5)));
    clients.push_back(std::make_shared<Client>(Client("John", "6", 6)));
    while (current_tick < tick_ammount)
    {
        supermarket->handle_roaming_clients(this->random_engine);
        supermarket->handle_registers();
        supermarket->handle_helpdesks();
        this->handle_clients();
        current_tick++;
    }
}