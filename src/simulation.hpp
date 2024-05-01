#include "supermarket.hpp"
#include <string>
class Simulation
{
private:
    unsigned int current_tick;
    unsigned int tick_ammount;
    void load_config(const std::string &config_filepath);
    // Highly questionable approach but it doesn't require unnecessary initializations
    std::unique_ptr<Supermarket> supermarket;
    std::vector<std::shared_ptr<Client>> clients;
    RandomType random_engine;
    void handle_clients();

public:
    // Constructor when we want to use a config file
    Simulation(const std::string &config_filepath);
    // Constructor when we want to use default config
    Simulation();
    void run();
};