#include "supermarket.hpp"
#include <string>
class Simulation
{
private:
    unsigned int current_tick;
    unsigned int tick_amount;
    void load_config(const std::string &config_filepath);
    // Highly questionable approach but it doesn't require unnecessary initializations
    Supermarket supermarket;
    std::vector<std::unique_ptr<Client>> clients;
    RandomType random_engine;
    void handle_clients();

public:
    // Constructor when we want to use a config file
    Simulation(const std::string &config_filepath);
    // Constructor when we want to use default config
    Simulation();
    void run();
};