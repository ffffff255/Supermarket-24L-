#include "client.hpp"

void Client::add_to_cart(std::unique_ptr<Product> product) noexcept
{
    this->cart.push_back(std::move(product));
}

bool Client::cart_empty() const noexcept
{
    return cart.empty();
}

std::unique_ptr<Product> Client::remove_from_cart()
{
    if (cart.empty())
    {
        // throw error
    }
    auto last_element = std::move(cart.back());
    cart.pop_back();
    return last_element;
}

const bool &Client::get_wants_invoice() const noexcept
{
    return wants_invoice;
}

const Location &Client::get_location() const noexcept
{
    return location;
}

void Client::set_location(const Location &location) noexcept
{
    this->location = location;
}

Client::Client(const std::string &first_name, const std::string &last_name, const unsigned int &client_id) : Human(first_name, last_name, client_id), wants_invoice{false}, location{Location::Outside} {}

Client::Client(const std::string &first_name, const std::string &last_name, const unsigned int &client_id, const bool &wants_invoice) : Human(first_name, last_name, client_id), wants_invoice{wants_invoice}, location{Location::Outside} {}

const std::vector<std::unique_ptr<Product>> &Client::get_cart() const noexcept
{
    return this->cart;
}

// Maybe just return the location and set it in pick_action
void Client::set_random_location(RandomType &random_engine) noexcept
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
Action Client::handle_get_action_outside_shop(unsigned int &random_num) const
{

    random_num %= 2;
    if (random_num)
        return Action::EnterMarket;
    return Action::Wait;
    // Calling pick action on a client at a service point shouldn't happen
    // Maybe we could throw an error
}

Action Client::pick_action(RandomType &random_engine)
{
    unsigned int random_num = random_engine();
    if (location == Location::Outside)
    {
        return handle_get_action_outside_shop(random_num);
    }
    if (location == Location::ServicePoint || location == Location::Unspecified)
    {
        return Action::Wait;
    }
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
    default:
        return Action::Wait;
    }
}
