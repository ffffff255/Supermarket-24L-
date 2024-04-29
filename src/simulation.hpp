#include "supermarket.hpp"
class Simulation
{
private:
    void load_config();
    Supermarket supermarket;
    void handle_roaming_clients();
    void handle_registers();
    void handle_help_spots();

public:
    void run();
};