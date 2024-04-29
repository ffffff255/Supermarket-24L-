#include "client.hpp"
Client::~Client() {}
void Client::pick_action() {}
void Client::add_to_cart(const Product &product)
{
    this->cart.push_back(std::make_shared<Product>(std::move(product)));
}
bool Client::is_cart_empty() const
{
    return cart.empty();
}
std::shared_ptr<Product> Client::remove_from_cart()
{
    if (cart.empty())
    {
        // throw error
    }
    auto last_element = cart.back();
    cart.pop_back();
    return last_element;
}