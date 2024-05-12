#include "simulation.hpp"
#include <format>
#include <algorithm>

void Simulation::load_config(const std::string &config_filepath) {}

Simulation::Simulation(const std::string &config_filepath) : current_tick{0}, tick_amount{100}, supermarket{Supermarket(2, 2, 2, 2)}, random_engine{std::minstd_rand(0)}
{
    // TODO actually load some config
    load_config(config_filepath);
}

// Change 0 to force actual randomness
Simulation::Simulation() : current_tick{0}, tick_amount{100}, supermarket{Supermarket(3, 2, 3, 2)}, random_engine{std::minstd_rand(0)} {}

void Simulation::handle_clients()
{
    for (auto it = clients.begin(); it != clients.end(); it++)
    {
        auto action = (*it)->pick_action(random_engine);
        if (action == Action::Wait)
        {
            std::cout << std::format("Client: {} {} waited \n", (*it)->get_first_name(), (*it)->get_last_name());
        }
        else if (action == Action::EnterMarket)
        {
            (*it)->set_location(Location::Snacks);
            std::cout << std::format("Client: {} {} walked in \n", (*it)->get_first_name(), (*it)->get_last_name());
            this->supermarket.add_client(std::move((*it)));
            std::erase(clients, nullptr);
            it--;
        }
        // Switch case errors out if you don't write everything and it does not make sense here
        // switch (client->pick_action(random_engine))
        // {
        // case Action::Wait:
        //     break;

        // case Action::EnterMarket:
        //     this->supermarket->add_client(client);
        //     auto it = std::remove_if(clients.begin(), clients.end(), [&](std::unique_ptr<Client> remove_candidate)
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
    clients.push_back(std::move(std::make_unique<Client>(Client("John", "1", 1))));
    clients.push_back(std::move(std::make_unique<Client>(Client("John", "2", 2))));
    clients.push_back(std::move(std::make_unique<Client>(Client("John", "3", 3))));
    clients.push_back(std::move(std::make_unique<Client>(Client("John", "4", 4))));
    clients.push_back(std::move(std::make_unique<Client>(Client("John", "5", 5))));
    clients.push_back(std::move(std::make_unique<Client>(Client("John", "6", 6))));
    while (current_tick < tick_amount)
    {
        supermarket.handle_roaming_clients(this->random_engine);
        supermarket.handle_registers();
        supermarket.handle_helpdesks();
        this->handle_clients();
        current_tick++;
    }
}