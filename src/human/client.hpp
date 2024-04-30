#include "human.hpp"
#include "../product/product.hpp"
#include <memory>
#include <vector>
#pragma once
class Client : public Human
{
private:
    // TODO add cart as a member after product is implemented
    std::vector<std::shared_ptr<Product>> cart;
    bool wants_invoice;
    Location location;

public:
    Client(const std::string &first_name, const std::string &last_name, const unsigned int &id);
    Client(const std::string &first_name, const std::string &last_name, const unsigned int &id, const bool &wants_invoice);
    void add_to_cart(std::shared_ptr<Product> product);
    std::shared_ptr<Product> remove_from_cart();
    bool is_cart_empty() const;
    void ask_question() const;
    const std::vector<std::shared_ptr<Product>> &get_cart() const;
    void check_price() const;
    bool get_wants_invoice() const;
    void go_to_register() const;
    Location get_location() const;
    void set_location(const Location &location);
    virtual void pick_action();
    virtual ~Client();
};