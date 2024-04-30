#include "client.hpp"
Client::~Client() {}
void Client::pick_action() {}
void Client::add_to_cart(std::shared_ptr<Product> product)
{
    this->cart.push_back(product);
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
bool Client::get_wants_invoice() const
{
    return wants_invoice;
}
Location Client::get_location() const
{
    return location;
}

void Client::set_location(const Location &location)
{
    this->location = location;
}