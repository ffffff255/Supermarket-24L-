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
#define SPAWN_RANGE U8P(0, 4)
#define CART_RANGE U8P(0, 6)
#define REG_RANGE U8P(1, 5)
#define ASS_RANGE U8P(1, 5)
#define STORE_RANGE U8P(1, 5)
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

template <typename R = std::minstd_rand, typename T = uint_fast32_t> // R - random engine type, T - random engine return value type
class Simulation
{
private:
    R random_engine_;
    unsigned int max_ticks_;                         // if 0, effectively don't run at all
    unsigned int client_spawn_interval_;             // if 0, no clients spawn beyond the initial ones
    unsigned short max_clients_;                     // max concurrent client amount, no limit if 0
    U8P client_spawn_range_;                         // no special cases for 0 as min/max
    U8P client_cart_range_;                          // no limit if 0, instead random chance to leave
    U8P open_reg_range_;                             // min must be at least 1
    U8P assistant_range_;                            // min must be at least 1?
    U8P storeman_range_;                             // min must be at least 1?
    std::unique_ptr<Supermarket<R, T>> supermarket_; // smart ptr to avoid unnecessary constructor/operator definitions
    void generate_supermarket_(std::shared_ptr<ProductStock> products);
    void spawn_clients_();

public:
    Simulation();
    Simulation(const R &random_engine,
               const unsigned int &max_ticks, const unsigned int &client_spawn_interval,
               const unsigned short &max_clients, const U8P &client_spawn_range, const U8P &client_cart_range,
               const U8P &open_register_range, const U8P &assistant_range, const U8P &storeman_range,
               const std::shared_ptr<ProductStock> &products);
    void set_output(const std::shared_ptr<Output> &output) noexcept;
    void run();
};

template <typename R, typename T>
void Simulation<R, T>::generate_supermarket_(std::shared_ptr<ProductStock> products)
{
    this->supermarket_ = std::make_unique<Supermarket<R, T>>(this->open_reg_range_.second, std::move(products));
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
    uint_fast8_t i;
    for (i = 0; i != open_regs; ++i)
    {
        name = RANDOM_NAME;
        surname = RANDOM_SURNAME;
        this->supermarket_->add_employee(std::make_unique<Cashier<T>>(name, surname, this->supermarket_->registers().at(i)));
    }
    for (i = 0; i != assistants; ++i)
    {
        name = RANDOM_NAME;
        surname = RANDOM_SURNAME;
        this->supermarket_->add_employee(std::make_unique<Assistant<T>>(name, surname, this->supermarket_->help_queue(), this->supermarket_->roaming_clients()));
    }
    for (i = 0; i != storemen; ++i)
    {
        name = RANDOM_NAME;
        surname = RANDOM_SURNAME;
        this->supermarket_->add_employee(std::make_unique<Storeman>(name, surname, this->supermarket_->product_stock()));
    }
}

template <typename R, typename T>
void Simulation<R, T>::spawn_clients_()
{
    if (this->client_spawn_range_.second == 0)
        return;
    uint_fast8_t count{this->client_spawn_range_.first}, cart_min{this->client_cart_range_.first};
    uint_fast8_t count_diff = this->client_cart_range_.second - this->client_cart_range_.first, cart_diff = this->client_cart_range_.second - this->client_cart_range_.first;
    uint_fast8_t max_cart, type;
    std::string name, surname;
    bool wants_invoice;
    std::unique_ptr<Client<T>> client;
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
            client = std::make_unique<NewClient<T>>(name, surname, max_cart, wants_invoice);
            break;
        case 2:
            client = std::make_unique<ScroogeClient<T>>(name, surname, max_cart, wants_invoice);
            break;
        default: // just in case someone forgets to update CLIENT_TYPES
            client = std::make_unique<Client<T>>(name, surname, max_cart, wants_invoice);
        }
        if (this->supermarket_->output_obj() != nullptr)
            *this->supermarket_->output_obj() << std::format("{} entered the supermarket\n", std::string(*client));
        this->supermarket_->add_client(std::move(client));
        --count;
    }
}

template <typename R, typename T>
inline Simulation<R, T>::Simulation() : Simulation<R, T>(R(T(RAND_SEED)),
                                                         MAX_TICKS, SPAWN_INTERVAL,
                                                         MAX_CLIENTS, SPAWN_RANGE, CART_RANGE,
                                                         REG_RANGE, ASS_RANGE, STORE_RANGE,
                                                         std::make_shared<ProductStock>(ProductStock{DEFAULT_PRODUCTS})) {}

template <typename R, typename T>
Simulation<R, T>::Simulation(const R &random_engine,
                             const unsigned int &max_ticks, const unsigned int &client_spawn_interval,
                             const unsigned short &max_clients, const U8P &client_spawn_range, const U8P &client_cart_range,
                             const U8P &open_register_range, const U8P &assistant_range, const U8P &storeman_range,
                             const std::shared_ptr<ProductStock> &products)
    : random_engine_{random_engine}, max_ticks_{max_ticks}, client_spawn_interval_{client_spawn_interval}, max_clients_{max_clients}
{
    if (client_spawn_range.second < client_spawn_range.first)
        throw RangeError("Invalid client spawn range");
    if (client_cart_range.second < client_cart_range.first)
        throw RangeError("Invalid client cart range");
    if (open_register_range.second < open_register_range.first)
        throw RangeError("Invalid open register range");
    if (open_register_range.first == 0)
        throw MinimumEmployeeError("Simulation must have at least 1 open register");
    if (assistant_range.second < assistant_range.first)
        throw RangeError("Invalid assistant range");
    if (assistant_range.first == 0)
        throw MinimumEmployeeError("Simulation must have at least 1 active assistant");
    if (storeman_range.second < storeman_range.first)
        throw RangeError("Invalid storeman range");
    if (storeman_range.first == 0)
        throw MinimumEmployeeError("Simulation must have at least 1 active storeman");
    if (products == nullptr)
        throw NullPtrError("Simulation received null product stock ptr");
    if (products->empty())
        throw EmptyProductStockError("Simulation received empty product stock");
    for (const auto &entry : *products)
        if (entry.first == nullptr)
            throw NullPtrError("Simulation received product stock with a nullptr entry");
    this->client_spawn_range_ = client_spawn_range;
    this->client_cart_range_ = client_cart_range;
    this->open_reg_range_ = open_register_range;
    this->assistant_range_ = assistant_range;
    this->storeman_range_ = storeman_range;
    this->generate_supermarket_(std::move(products));
}

template <typename R, typename T>
inline void Simulation<R, T>::set_output(const std::shared_ptr<Output> &output) noexcept
{
    this->supermarket_->set_output(output);
}

template <typename R, typename T>
void Simulation<R, T>::run()
{
    if (this->max_ticks_ == 0)
        return; // effectively don't run at all
    this->spawn_clients_();
    if (this->supermarket_->output_obj() != nullptr)
    {
        if (this->client_spawn_interval_ != 0 && this->client_spawn_range_.second != 0)
        {
            for (unsigned int i = 1; i != this->max_ticks_; ++i)
            {
                this->supermarket_->client_actions(this->random_engine_);
                this->supermarket_->commence_work();
                *(this->supermarket_->output_obj()) << std::format("\t[End of iteration {}/{}]\n", i, this->max_ticks_);
                if (i % this->client_spawn_interval_ == 0) // causes the .spawn_clients() method to be called every n interval
                    this->spawn_clients_();
            }
        }
        else // special case for no further client spawns
        {
            for (unsigned int i = 1; i != this->max_ticks_; ++i)
            {
                this->supermarket_->client_actions(this->random_engine_);
                this->supermarket_->commence_work();
                *(this->supermarket_->output_obj()) << std::format("\t[End of iteration {}/{}]\n", i, this->max_ticks_);
            }
        }
        this->supermarket_->collect_receipts();
    }
    else // special case for no output
    {
        if (this->client_spawn_interval_ != 0 && this->client_spawn_range_.second != 0)
        {
            for (unsigned int i = 1; i != this->max_ticks_; ++i)
            {
                this->supermarket_->client_actions(this->random_engine_);
                this->supermarket_->commence_work();
                if (i % this->client_spawn_interval_ == 0) // causes the .spawn_clients() method to be called every n interval
                    this->spawn_clients_();
            }
        }
        else // special case for no further client spawns
        {
            for (unsigned int i = 1; i != this->max_ticks_; ++i)
            {
                this->supermarket_->client_actions(this->random_engine_);
                this->supermarket_->commence_work();
            }
        }
    }
}
