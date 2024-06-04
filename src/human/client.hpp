#include "human.hpp"
#include "../product/product.hpp"
#include <memory>
#include <vector>
#include <random>
using RandomType = std::linear_congruential_engine<std::uint_fast32_t, 48271, 0, 2147483647>;
#pragma once

enum class Action
{
    GoToRegister,
    CheckPrice,
    GoToLocation,
    AskQuestion,
    PickProduct,
    Wait,
    EnterMarket,
};

class Client : public Human
{
protected:
    std::vector<std::unique_ptr<Product>> cart;
    const bool wants_invoice;
    Location location;
    void set_random_location(RandomType &random_engine) noexcept;
    Action handle_get_action_outside_shop(unsigned int &random_num) const;

public:
    Client(const std::string &first_name, const std::string &last_name, const unsigned int &id);
    Client(const std::string &first_name, const std::string &last_name, const unsigned int &id, const bool &wants_invoice);
    void add_to_cart(std::unique_ptr<Product> product) noexcept;
    std::unique_ptr<Product> remove_from_cart();
    bool cart_empty() const noexcept;
    const std::vector<std::unique_ptr<Product>> &get_cart() const noexcept;
    void check_price() const;
    const bool &get_wants_invoice() const noexcept;
    void go_to_register() const;
    const Location &get_location() const noexcept;
    void set_location(const Location &location) noexcept;
    virtual Action pick_action(RandomType &random_engine);
    virtual ~Client() = default;
};
