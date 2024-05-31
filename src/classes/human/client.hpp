#pragma once
#include <memory>
#include <vector>
#include <random>
#include "../product/product.hpp"
#include "human.hpp"

enum class Action
{
    AskQuestion,
    GoToLocation,
    CheckPrice,
    PickProduct,
    Leave,
};

class Client : public Human
{
private:
    const bool wants_invoice;
    Location location;
    std::vector<std::unique_ptr<Product>> cart;
    void set_random_location(RandomType &random_engine) noexcept;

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