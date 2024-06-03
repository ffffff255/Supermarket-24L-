#pragma once
#include <chrono>
#include "human/assistant.hpp"
#include "human/cashier.hpp"
#include "human/storeman.hpp"
#include "supermarket.hpp"
#include "human/scrooge_client.hpp"
#include "human/new_client.hpp"
#define CLIENT_TYPES 3
#define RAND_SEED std::chrono::system_clock::now().time_since_epoch().count()
#define MAX_TICKS 100
#define SPAWN_INTERVAL 5
#define MAX_CLIENTS 25
#define REG_RANGE 1, 5
#define ASS_RANGE 1, 5
#define STORE_RANGE 1, 5
#define SPAWN_RANGE 2, 4
#define CART_RANGE 1, 3
#define DEFAULT_PRODUCTS std::make_pair<std::shared_ptr<Product>, unsigned short>(std::make_shared<Product>(Section::Drink, "Apple Juice", 500, VAT::C), 12), \
                         std::make_pair<std::shared_ptr<Product>, unsigned short>(std::make_shared<Product>(Section::Snack, "Cookies", 1200, VAT::A), 15),    \
                         std::make_pair<std::shared_ptr<Product>, unsigned short>(std::make_shared<Product>(Section::Hygiene, "Shampoo", 2540, VAT::B), 10),  \
                         std::make_pair<std::shared_ptr<Product>, unsigned short>(std::make_shared<Product>(Section::BakedGoods, "Bread", 666, VAT::D), 20),  \
                         std::make_pair<std::shared_ptr<Product>, unsigned short>(std::make_shared<Product>(Section::Alcohol, "Tequila", 4569, VAT::A), 7)
const std::vector<std::string> NAMES = {"Adam", "Bob", "Charlie", "Dick", "Edward", "Felicia", "Greg", "Hannah", "Iris", "Jane", "Kate", "Leon", "Mark", "Noah", "Owen",
                                        "Patrick", "Quentin", "Rose", "Scarlet", "Todd", "U.E.", "Valentina", "Wilfred", "Xavier", "Yosef", "Zaria"};
const std::vector<std::string> SURNAMES = {"Avarice", "Berry", "Cheese", "Doe", "Evergreen", "Fitzgerald", "Green", "Howard", "Instant", "June", "Kann", "Loud",
                                           "Maidenless", "Nevel", "Ostrich", "Precious", "Quinn", "Red", "Smith", "Tarantino", "Umbra", "Valentine", "White", "Xanthe",
                                           "Yareli", "Z"};
#define RANDOM_NAME NAMES[this->random_engine_() % NAMES.size()]
#define RANDOM_SURNAME SURNAMES[this->random_engine_() % SURNAMES.size()]

using U8P = std::pair<uint_fast8_t, uint_fast8_t>;

template <typename R = std::minstd_rand, typename T = uint_fast32_t> // R - random engine type, T - random engine return value type
class Simulation
{
private:
    R random_engine_;
    unsigned int max_ticks_;             // if 0, run until type limit reached? (or just don't run at all?)
    unsigned int client_spawn_interval_; // if 0, no clients spawn beyond the initial ones
    unsigned short max_clients_;         // max concurrent client amount, no limit if 0
    U8P client_spawn_range_;             // no special cases for 0 as min/max
    U8P client_cart_range_;              // no limit if 0, instead random chance to leave
    U8P open_reg_range_;                 // min must be at least 1
    U8P assistant_range_;                // min must be at least 1?
    U8P storeman_range_;                 // min must be at least 1?
    unsigned int millis_delay_;
    std::unique_ptr<Supermarket<R, T>> supermarket_; // smart ptr to avoid unnecessary constructor/operator definitions
    void generate_supermarket_(const std::string &output_filepath);
    void spawn_clients_();

public:
    // Simulation() noexcept; // assumes that the default values won't cause errors, at least until we create validation functions
    Simulation(const std::string &config_filepath = "config.txt", const std::string &output_filepath = "output.txt", const unsigned int &millis_delay = 1000) noexcept;
    void run();
};

template <typename R, typename T>
void Simulation<R, T>::generate_supermarket_(const std::string &output_filepath)
{
    auto output = std::make_shared<Output>(output_filepath, this->millis_delay_);
    this->supermarket_ = std::make_unique<Supermarket<R, T>>(this->open_reg_range_.second, std::make_shared<ProductStock>(ProductStock{DEFAULT_PRODUCTS}), output);
    uint_fast8_t open_regs{this->open_reg_range_.first}, assistants{this->assistant_range_.first}, storemen{this->storeman_range_.first};
    uint_fast8_t reg_diff = this->open_reg_range_.second - this->open_reg_range_.first,
                 ass_diff = this->assistant_range_.second - this->assistant_range_.first,
                 store_diff = this->storeman_range_.second - this->storeman_range_.first;
    if (reg_diff != 0)
        open_regs += this->random_engine_() % reg_diff;
    if (ass_diff != 0)
        assistants += this->random_engine_() % ass_diff;
    if (store_diff != 0)
        storemen += this->random_engine_() % store_diff;
    std::string name, surname;
    for (uint_fast8_t i = 0; i != open_regs; ++i)
    {
        name = RANDOM_NAME;
        surname = RANDOM_SURNAME;
        this->supermarket_->add_employee(std::make_unique<Cashier<T>>(name, surname, this->supermarket_->registers().at(i)));
        // Just assigned a cashier to the register, assume it's open
        this->supermarket_->registers().at(i)->set_open(true);
    }
    for (uint_fast8_t i = 0; i != assistants; ++i)
    {
        name = RANDOM_NAME;
        surname = RANDOM_SURNAME;
        this->supermarket_->add_employee(std::make_unique<Assistant<T>>(name, surname, this->supermarket_->help_queue(), this->supermarket_->roaming_clients()));
    }
    for (uint_fast8_t i = 0; i != storemen; ++i)
    {
        name = RANDOM_NAME;
        surname = RANDOM_SURNAME;
        // this->supermarket_->add_employee(std::make_unique<Storeman>(name, surname, this->supermarket_->product_stock()));
    }
}

template <typename R, typename T>
void Simulation<R, T>::spawn_clients_()
{
    uint_fast8_t count{this->client_spawn_range_.first}, cart_min{this->client_cart_range_.first};
    uint_fast8_t count_diff = this->client_cart_range_.second - this->client_cart_range_.first, cart_diff = this->client_cart_range_.second - this->client_cart_range_.first;
    uint_fast8_t max_cart, type;
    std::string name, surname;
    bool wants_invoice;
    if (count_diff != 0)
        count += this->random_engine_() % count_diff;
    while (count != 0 && (this->supermarket_->total_clients() != this->max_clients_ || this->max_clients_ == 0))
    {
        type = this->random_engine_() % CLIENT_TYPES;
        name = RANDOM_NAME;
        surname = RANDOM_SURNAME;
        max_cart = cart_min + (this->random_engine_() % cart_diff);
        wants_invoice = this->random_engine_() % 2;
        switch (type)
        {
        case 1:
            this->supermarket_->add_client(std::make_unique<NewClient<T>>(name, surname, max_cart, wants_invoice));
            break;
        case 2:
            this->supermarket_->add_client(std::make_unique<ScroogeClient<T>>(name, surname, max_cart, wants_invoice));
            break;
        default: // just in case someone forgets to update CLIENT_TYPES
            this->supermarket_->add_client(std::make_unique<Client<T>>(name, surname, max_cart, wants_invoice));
            break;
        }
        --count;
    }
}

template <typename R, typename T>
inline Simulation<R, T>::Simulation(const std::string &config_filepath, const std::string &output_filepath, const unsigned int &millis_delay) noexcept : random_engine_{T(RAND_SEED)}, max_ticks_{MAX_TICKS}, client_spawn_interval_{SPAWN_INTERVAL}, max_clients_{MAX_CLIENTS},
                                                                                                                                                         client_spawn_range_{SPAWN_RANGE}, client_cart_range_{CART_RANGE}, open_reg_range_{REG_RANGE}, assistant_range_{ASS_RANGE},
                                                                                                                                                         storeman_range_{STORE_RANGE}, millis_delay_{millis_delay}
{
    this->generate_supermarket_(output_filepath);
}

template <typename R, typename T>
void Simulation<R, T>::run()
{
    this->spawn_clients_();
    if (this->client_spawn_interval_ == 0) // special case for no further client spawns
    {
        for (unsigned int i = 1; i <= this->max_ticks_; ++i)
        {
            this->supermarket_->client_actions(this->random_engine_);
            this->supermarket_->commence_work();
            *(this->supermarket_)->get_output() << "End of loop iteration";
        }
    }
    else
    {
        for (unsigned int i = 1; i <= this->max_ticks_; ++i)
        {
            this->supermarket_->client_actions(this->random_engine_);
            this->supermarket_->commence_work();
            if (i % this->client_spawn_interval_ == 0) // causes the .spawn_clients() method to be called every n interval
                this->spawn_clients_();
            *(this->supermarket_->get_output()) << "End of loop iteration ";
        }
    }
}
