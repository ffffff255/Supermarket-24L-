#pragma once
#include <memory>
#include <vector>
#include <queue>
#include "../section.hpp"
#include "../product.hpp"
#include "human.hpp"

enum class Action : uint_fast8_t // int value equal to action time needed
{
    Enter, // implied completed default action upon construction
    PickProduct = 1,
    AskQuestion = 5,
    GoToLocation = 3,
    CheckPrice = 1,
    AddToCart = 1,
    Leave = 3,
};

template <typename T = uint_fast32_t>
class Client : public Human
{
protected:
    const uint_fast8_t max_cart_;
    const bool wants_invoice_;
    Section location_;
    Action current_action_;
    std::shared_ptr<Product> desired_product_;
    std::vector<std::shared_ptr<Product>> cart_;

public:
    Client(const std::string &name, const std::string &surname, const uint_fast8_t &max_cart = 0, bool &wants_invoice = false);
    const uint_fast8_t &shopping_list_length() const noexcept;
    const bool &wants_invoice() const noexcept;
    const Section &current_location() const noexcept;
    const Action &current_action() const noexcept;
    const std::shared_ptr<Product> &desired_product() const noexcept;
    const std::vector<std::shared_ptr<Product>> &cart() const noexcept;
    bool cart_empty() const noexcept;
    virtual void pick_action(const T &random_number);
    void set_action(const Action &action) noexcept;
    void pick_desired_product(const std::shared_ptr<Product> &product);
    // void demand_info(); // not sure if necessary
    void go_to(const Section &location) noexcept;
    // void check_price(const std::shared_ptr<Product> &product) const; // likely also unnecessary
    void add_to_cart(std::shared_ptr<Product> product) noexcept;
    std::shared_ptr<Product> pop_cart();
    // void go_to_register(); // probably also handled by the Simulation
    virtual ~Client() = default;
};

template <typename T = uint_fast32_t>
using ClientQueue = std::queue<std::unique_ptr<Client<T>>>;