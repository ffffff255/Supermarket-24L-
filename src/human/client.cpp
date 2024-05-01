#include "client.hpp"
Client::~Client() {}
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
Client::Client(const std::string &first_name, const std::string &last_name, const unsigned int &client_id) : Human(first_name, last_name, client_id), wants_invoice{false}, location{Location::Outside}
{
}
Client::Client(const std::string &first_name, const std::string &last_name, const unsigned int &client_id, const bool &wants_invoice) : Human(first_name, last_name, client_id), wants_invoice{wants_invoice}, location{Location::Outside}
{
}
const std::vector<std::shared_ptr<Product>> &Client::get_cart() const
{
    return this->cart;
}

// Maybe just return the location and set it in pick_action
void Client::set_random_location(std::linear_congruential_engine<std::uint_fast32_t, 48271, 0, 2147483647> &random_engine)
{
    unsigned int random_num = random_engine();
    random_num %= 4;
    switch (random_num)
    {
    case 0:
        this->location = Location::Snacks;
        break;
    case 1:
        this->location = Location::Hygiene;
        break;
    case 2:
        this->location = Location::Food;
        break;
    case 3:
        this->location = Location::Drinks;
        break;

    default:
        break;
    }
}

Action Client::pick_action(std::linear_congruential_engine<std::uint_fast32_t, 48271, 0, 2147483647> &random_engine)
{
    unsigned int random_num = random_engine();

    if (location == Location::Outside)
    {
        random_num %= 2;
        switch (random_num)
        {
        case 0:
            return Action::Wait;
        case 1:
            return Action::EnterMarket;
        }
    }
    // Calling pick action on a client at a service point shouldn't happen
    // Maybe we could throw an error
    else if (location == Location::ServicePoint || location == Location::Unspecified)
    {
        return Action::Wait;
    }
    else
    {
        // TODO tweak the probability later
        random_num %= 5;
        switch (random_num)
        {
        case 0:
            return Action::CheckPrice;
        case 1:
            set_random_location(random_engine);
            return Action::GoToLocation;
        case 2:
            return Action::GoToRegister;
        case 3:
            return Action::AskQuestion;
        case 4:
            return Action::PickProduct;
        }
        return Action::Wait;
    }
    return Action::Wait;
}
