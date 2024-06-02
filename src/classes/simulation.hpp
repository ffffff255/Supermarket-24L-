#pragma once
#include <string>
#include "supermarket.fwd.hpp"
#include "supermarket.hpp"

using U8P = std::pair<uint_fast8_t, uint_fast8_t>;

template <typename R = std::minstd_rand, typename T = uint_fast32_t> // R - random engine type, T - random engine return value type
class Simulation
{
private:
    R random_engine_;
    unsigned int max_ticks_;                         // if 0, run until type limit reached? (or just don't run at all?)
    unsigned int client_spawn_interval_;             // if 0, no clients spawn beyond the initial ones
    unsigned short max_clients_;                     // max concurrent client amount, no limit if 0
    U8P client_spawn_range_;                         // no special cases for 0 as min/max
    U8P client_cart_range_;                          // no limit if 0, instead random chance to leave
    U8P open_reg_range_;                             // min must be at least 1
    U8P assistant_range_;                            // min must be at least 1?
    U8P storeman_range_;                             // min must be at least 1?
    std::unique_ptr<Supermarket<R, T>> supermarket_; // smart ptr to avoid unnecessary constructor/operator definitions
    void generate_supermarket_(const std::string &output_filepath = "output.txt");
    void spawn_clients_();

public:
    Simulation() noexcept; // assumes that the default values won't cause errors, at least until we create validation functions
    Simulation(const std::string &config_filepath, const std::string &output_filepath);
    void run();
};