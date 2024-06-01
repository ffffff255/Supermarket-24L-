#include <chrono>
#include <format>
#include <algorithm>
#include "human/assistant.hpp"
#include "human/cashier.hpp"
#include "human/storeman.hpp"
#include "product.hpp"
#include "simulation.hpp"

#define CLIENT_TYPES 3
#define TIME_SEED std::chrono::system_clock::now().time_since_epoch().count()
#define MAX_TICKS 100
#define SPAWN_INTERVAL 5
#define MAX_CLIENTS 25
#define REG_RANGE 1, 5
#define ASS_RANGE 1, 5
#define STORE_RANGE 1, 5
#define SPAWN_RANGE 0, 4
#define CART_RANGE 0, 0
#define DEFAULT_PRODUCTS                                                            \
    {std::make_shared<Product>(Section::Drink, "Apple Juice", 500, VAT::C), 12},   \
        {std::make_shared<Product>(Section::Snack, "Cookies", 1200, VAT::A), 15},   \
        {std::make_shared<Product>(Section::Hygiene, "Shampoo", 2540, VAT::B), 10}, \
        {std::make_shared<Product>(Section::BakedGoods, "Bread", 666, VAT::D), 20}, \
        {std::make_shared<Product>(Section::Alcohol, "Tequila", 4569, VAT::A), 7},
const std::vector<const std::string> NAMES = {"Adam", "Bob", "Charlie", "Dick", "Edward", "Felicia", "Greg", "Hannah", "Iris", "Jane", "Kate", "Leon", "Mark", "Noah", "Owen", "Patrick", "Quentin", "Rose", "Scarlet", "Todd", "U.E.", "Valentina", "Wilfred", "Xavier", "Yosef", "Zaria"};
const std::vector<const std::string> SURNAMES = {"Avarice", "Berry", "Cheese", "Doe", "Evergreen", "Fitzgerald", "Green", "Howard", "Instant", "June", "Kann", "Loud", "Maidenless", "Nevel", "Ostrich", "Precious", "Quinn", "Red", "Smith", "Tarantino", "Umbra", "Valentine", "White", "Xanthe", "Yareli", "Z"};
#define RANDOM_NAME NAMES[this->random_engine() % NAMES.size()]
#define RANDOM_SURNAME SURNAMES[this->random_engine() % SURNAMES.size()]
#define RANDOM_BOOL this->random_engine() % 2

void Simulation::generate_supermarket()
{
    this->supermarket = std::make_unique<Supermarket>(this->open_reg_range.second, std::make_unique<ProductStock>(this->products));
    uint_fast8_t open_regs{this->open_reg_range.first}, assistants{this->assistant_range.first}, storemen{this->storeman_range.first};
    uint_fast8_t reg_diff{this->open_reg_range.second - this->open_reg_range.first},
        ass_diff{this->assistant_range.second - this->assistant_range.first},
        store_diff{this->storeman_range.second - this->storeman_range.first};
    if (reg_diff != 0)
        open_regs += this->random_engine() % reg_diff;
    if (ass_diff != 0)
        assistants += this->random_engine() % ass_diff;
    if (store_diff != 0)
        storemen += this->random_engine() % store_diff;
    std::string name, surname;
    for (uint_fast8_t i = 0; i != open_regs; ++i)
    {
        name = RANDOM_NAME;
        surname = RANDOM_SURNAME;
        supermarket->add_employee(std::make_unique<Cashier>(name, surname));
    }
    for (uint_fast8_t i = 0; i != assistants; ++i)
    {
        name = RANDOM_NAME;
        surname = RANDOM_SURNAME;
        supermarket->add_employee(std::make_unique<Assistant>(name, surname));
    }
    for (uint_fast8_t i = 0; i != storemen; ++i)
    {
        name = RANDOM_NAME;
        surname = RANDOM_SURNAME;
        supermarket->add_employee(std::make_unique<Storeman>(name, surname));
    }
    this->supermarket->assign_tasks();
}

void Simulation::spawn_clients()
{
    uint_fast8_t count{this->client_spawn_range.first};
    uint_fast8_t c_diff{this->client_cart_range.second - this->client_cart_range.first};
    uint_fast8_t type;
    std::string name, surname;
    bool wants_invoice;
    if (c_diff != 0)
        count += this->random_engine() % c_diff;
    while (count != 0 && (this->supermarket->total_clients() != this->max_clients || this->max_clients == 0))
    {
        type = this->random_engine() % CLIENT_TYPES;
        name = RANDOM_NAME;
        surname = RANDOM_SURNAME;
        wants_invoice = RANDOM_BOOL;
        switch (type)
        {
        case 1:
            this->supermarket->add_client(std::move(std::make_unique<NewClient>(/*args*/)));
            break;
        case 2:
            this->supermarket->add_client(std::move(std::make_unique<ScroogeClient>(/*args*/)));
            break;
        default: // just in case someone forgets to update CLIENT_TYPES
            this->supermarket->add_client(std::move(std::make_unique<Client>(/*args*/)));
            break;
        }
        --count;
    }
}

Simulation::Simulation() noexcept : max_ticks{MAX_TICKS}, client_spawn_interval{SPAWN_INTERVAL}, max_clients{MAX_CLIENTS}, client_spawn_range{SPAWN_RANGE}, client_cart_range{CART_RANGE}, open_reg_range{REG_RANGE}, assistant_range{ASS_RANGE}, storeman_range{STORE_RANGE}, products{DEFAULT_PRODUCTS}
{
    this->generate_supermarket();
}

Simulation::Simulation(const std::string &config_filepath)
{
    // implement config loading, validation and stuff
}

void Simulation::run()
{
    this->random_engine = RandomType(TIME_SEED);
    this->spawn_clients();
    if (this->client_spawn_interval == 0) // special case for no further client spawns
    {
        for (unsigned int i = 1; i <= this->max_ticks; ++i)
        {
            this->supermarket->client_actions(this->random_engine);
            this->supermarket->employee_reactions(this->random_engine);
        }
    }
    else
    {
        for (unsigned int i = 1; i <= this->max_ticks; ++i)
        {
            this->supermarket->client_actions(this->random_engine);
            this->supermarket->employee_reactions(this->random_engine);
            if (i % this->client_spawn_interval == 0)
                this->spawn_clients();
        }
    }
}
