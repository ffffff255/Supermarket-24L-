#pragma once
#include <memory>
#include <vector>
#include <random>
#include "../section.hpp"
#include "../product/product.hpp"
#include "human.hpp"

enum class Action : uint_fast8_t // int value equal to action time needed
{
    Enter, // implied default action upon construction
    PickProduct = 1,
    AskQuestion = 5,
    GoToLocation = 3,
    CheckPrice = 1,
    AddToCart = 1,
    Leave = 3,
};

template <typename T=uint_fast32_t> class Client : public Human
{
private:
    const uint_fast8_t max_cart_; // basically shopping list length
    const bool wants_invoice_;
    Section location_;
    Action current_action_;
    std::shared_ptr<Product> desired_product_;
    std::vector<std::shared_ptr<Product>> cart_;

public:
    Client(const std::string &name, const std::string &surname, const uint_fast8_t &max_cart, bool &wants_invoice);
    const bool &wants_invoice() const noexcept;
    const Section &current_location() const noexcept;
    const std::vector<std::shared_ptr<Product>> &cart() const noexcept;
    bool cart_empty() const noexcept;
    virtual void pick_action(const T &random_number);
    void set_action(const Action &action) noexcept;
    void pick_desired_product(const std::shared_ptr<Product> &product);
    void demand_info(); // not sure if necessary
    void go_to(const Location &location) noexcept;
    void check_price(const std::shared_ptr<Product> &product) const;
    void add_to_cart(std::shared_ptr<Product> product) noexcept;
    std::shared_ptr<Product> pop_cart();
    void go_to_register() const;
    virtual ~Client() = default;
};