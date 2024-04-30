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
Client::Client(const std::string &first_name, const std::string &last_name, const unsigned int &client_id) : Human(first_name, last_name, client_id), wants_invoice{false}, location{Location::Unspecified}
{
}
Client::Client(const std::string &first_name, const std::string &last_name, const unsigned int &client_id, const bool &wants_invoice) : Human(first_name, last_name, client_id), wants_invoice{wants_invoice}, location{Location::Unspecified}
{
}
const std::vector<std::shared_ptr<Product>> &Client::get_cart() const
{
    return this->cart;
}
