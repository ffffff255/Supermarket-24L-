#include "client.hpp"
#define CLIENT_Q_CHANCE 1 // chance to ask questions
#define CLIENT_Q_OUT_OF 5
#define CLIENT_P_CHANCE 2 // chance to check price
#define CLIENT_P_OUT_OF 5
#define CLIENT_L_CHANCE 1 // chance to leave after adding a product to cart (only if max size is 0)
#define CLIENT_L_OUT_OF 4

void Client::add_to_cart(std::unique_ptr<Product> product) noexcept
{
    this->cart.push_back(std::move(product));
}

template <typename T>
Client<T>::Client(const std::string &name, const std::string &surname, const bool &wants_invoice=false) : Human(name, surname), wants_invoice_{wants_invoice}, location_{Section::Entrance}, current_action_{Action::Enter} {}

template <typename T>
const bool &Client<T>::wants_invoice() const noexcept
{
    return this->wants_invoice_;
}

template <typename T>
const Section &Client<T>::current_location() const noexcept
{
    return this->location_;
}

template <typename T>
const std::vector<std::shared_ptr<Product>> &Client<T>::cart() const noexcept
{
    return this->cart_;
}

template <typename T>
bool Client<T>::cart_empty() const noexcept
{
    return this->cart_.empty();
}

template <typename T>
void Client<T>::pick_action(const T &random_number)
{
    if (this->action_time_==0)
    {
        switch (this->current_action_)
        {
        case Action::Enter:
            this->set_action(Action::PickProduct);
            break;
        case Action::PickProduct:
            if (random_number%CLIENT_Q_OUT_OF<CLIENT_Q_CHANCE)
            {
                this->set_action(Action::AskQuestion);
                break;
            }
        case Action::AskQuestion:
            this->set_action(Action::GoToLocation);
            break;
        case Action::GoToLocation:
            this->go_to(this->desired_product_->location());
            if (random_number%CLIENT_P_OUT_OF<CLIENT_P_CHANCE)
            {
                this->set_action(Action::CheckPrice);
                break;
            }
        case Action::CheckPrice:
            this->set_action(Action::AddToCart);
            break;
        case Action::AddToCart:
            if ((this->cart_.size()<this->max_cart_) || (this->max_cart_==0 && random_number%CLIENT_L_OUT_OF<CLIENT_L_CHANCE))
                this->set_action(Action::PickProduct);
            else this->set_action(Action::Leave);
            break;
        }
    }
    --(this->action_time_);
}

template <typename T>
void Client<T>::set_action(const Action &action) noexcept
{
    this->current_action_ = action;
    this->action_time_ = static_cast<uint_fast8_t>(action);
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

const std::vector<std::unique_ptr<Product>> &Client::get_cart() const noexcept
{
    return this->cart;
}

Action Client::pick_action(RandomType &random_engine)
{
    unsigned int random_num = random_engine();

    if (location == Location::Outside)
    {
        random_num %= 2;
        if (random_num) return Action::EnterMarket;
        return Action::Wait;
    }
    // Calling pick action on a client at a service point shouldn't happen
    // Maybe we could throw an error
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
