#include "service_point/register.hpp"
#include "service_point/help_desk.hpp"
#include "human/assistant.hpp"
#include <utility>
class Supermarket
{
private:
    std::vector<std::shared_ptr<Client>> roaming_clients;
    // This should probably be analogous to the way registers work
    std::vector<std::shared_ptr<Register>> registers;
    std::vector<std::shared_ptr<HelpDesk>> helpdesks;
    // Stores product type and quantity
    // std::vector<std::pair<Product, unsigned int>> stocked_products;

public:
    Supermarket(const unsigned int &total_registers, const unsigned int &open_registers, const unsigned int &total_helpdesks, const unsigned int &open_helpdesks);
    std::shared_ptr<Register> get_least_popular_register();
    std::shared_ptr<HelpDesk> get_least_popular_helpdesk();
    void handle_registers();
    void handle_helpdesks();
};