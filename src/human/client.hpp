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

public:
    using Human::Human;
    // TODO Implement after product is implemented
    void add_to_cart(const Product &product);
    std::shared_ptr<Product> remove_from_cart();
    bool is_cart_empty() const;
    void ask_question() const;
    void check_price() const;
    void go_to_register() const;
    virtual void pick_action();
    virtual ~Client();
};