#pragma once
#include <string>
#include "supermarket.hpp"

using U8P = std::pair<uint_fast8_t, uint_fast8_t>;

class Simulation
{
private:
    RandomType random_engine;
    unsigned int max_ticks; // if 0, run until type limit reached? (or just don't run at all?)
    unsigned int client_spawn_interval; // if 0, no clients spawn beyond the initial ones
    unsigned short max_clients; // max concurrent client amount, no limit if 0
    U8P client_spawn_range; // no special cases for 0 as min/max
    U8P client_cart_range; // no limit if max is 0, instead random chance to leave
    U8P open_reg_range; // min must be at least 1
    U8P assistant_range; // min must be at least 1?
    U8P storeman_range; // min must be at least 1?
    ProductStock products;
    std::unique_ptr<Supermarket> supermarket; // unique ptr to avoid unnecessary constructor/operator definitions
    void generate_supermarket();
    void spawn_clients();

public:
    Simulation() noexcept; // assumes that the default values won't cause errors, at least until we create validation functions
    Simulation(const std::string &config_filepath);
    void run();
};