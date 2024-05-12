#include "service_point/register.hpp"
#include "service_point/help_desk.hpp"
#include "human/assistant.hpp"
using ClientIterator = std::vector<std::unique_ptr<Client>>::iterator;
#include <utility>
class Supermarket
{

private:
    std::vector<std::unique_ptr<Client>> roaming_clients;
    // This should probably be analogous to the way registers work
    std::vector<std::unique_ptr<Register>> registers;
    std::vector<std::unique_ptr<HelpDesk>> helpdesks;
    // TODO dear GOD, change that before we submit the project
    void move_client_to_register(const std::vector<std::unique_ptr<Register>>::iterator &reg, std::unique_ptr <Client> client, ClientIterator &clit);
    void move_client_to_helpdesk(const std::vector<std::unique_ptr<HelpDesk>>::iterator &desk, std::unique_ptr <Client> client, ClientIterator &clit);
    // Stores product type and quantity
    // std::vector<std::pair<Product, unsigned int>> stocked_products;

public:
    Supermarket(const unsigned int &total_registers, const unsigned int &open_registers, const unsigned int &total_helpdesks, const unsigned int &open_helpdesks);
    std::vector<std::unique_ptr<Register>>::iterator get_least_popular_register();
    std::vector<std::unique_ptr<HelpDesk>>::iterator get_least_popular_helpdesk();
    void handle_registers();
    void handle_helpdesks();
    void handle_roaming_clients(RandomType &random_engine);
    void add_client(std::unique_ptr<Client> client) noexcept;
    // Collects the bills from registers, prints the total ammount of money made
    void collect_bills();
};