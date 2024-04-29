#include "service_point/register.hpp"
#include "human/assistant.hpp"
#include <utility>
class Supermarket
{
private:
    std::vector<std::unique_ptr<Client>> roaming_clients;
    // This should probably be analogous to the way registers work
    std::vector<std::unique_ptr<Assistant>> assistants;
    std::vector<std::shared_ptr<Register>> registers;
    // Stores product type and quantity
    // std::vector<std::pair<Product, unsigned int>> stocked_products;

public:
    Supermarket(const unsigned int &total_registers, const unsigned int &open_registers);
    std::shared_ptr<Register> get_least_popular_register();
    void handle_registers();
};