#include "client.hpp"
#define CLIENT_Q_CHANCE 1 // chance to ask questions
#define CLIENT_Q_OUT_OF 5
#define CLIENT_P_CHANCE 2 // chance to check price
#define CLIENT_P_OUT_OF 5
#define CLIENT_L_CHANCE 1 // chance to leave after adding a product to cart (only if max size is 0)
#define CLIENT_L_OUT_OF 4

template <typename T>
Client<T>::Client(const std::string &name, const std::string &surname,
                  const uint_fast8_t &max_cart, bool &wants_invoice) : Human(name, surname),
                                                                       max_cart_{max_cart}, wants_invoice_{wants_invoice},
                                                                       location_{Section::Entrance}, current_action_{Action::Enter} {}

template <typename T>
const uint_fast8_t &Client<T>::shopping_list_length() const noexcept
{
    return this->max_cart_;
}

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
const Action &Client<T>::current_action() const noexcept
{
    return this->current_action_;
}

template <typename T>
const std::shared_ptr<Product> &Client<T>::desired_product() const noexcept
{
    return this->desired_product_;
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
    if (this->action_completed())
    {
        switch (this->current_action_)
        {
        case Action::Enter:
            this->set_action(Action::PickProduct);
            break;
        case Action::PickProduct:
            if (this->location_ != this->desired_product_->section())
            {
                if (random_number % CLIENT_Q_OUT_OF < CLIENT_Q_CHANCE)
                {
                    this->set_action(Action::AskQuestion);
                    break;
                }
                // else go next, to the completed AskQuestion case
            }
            else // they're already at the product's location
            {
                goto already_there; // kind of a very special case
                // alternative, if goto is bad practice:
                // this->current_action_ = Action::GoToLocation;
                // this->pick_action(random_number); // effectively jump to the GoToLocation case
                //++(this->action_time_); // prevent doubled decrementation
                break;
            }
        case Action::AskQuestion:
            this->set_action(Action::GoToLocation);
            break;
        case Action::GoToLocation:
        already_there:
            if (random_number % CLIENT_P_OUT_OF < CLIENT_P_CHANCE)
            {
                this->set_action(Action::CheckPrice);
                break;
            }
            // else go next, to the completed CheckPrice case
        case Action::CheckPrice:
            this->set_action(Action::AddToCart);
            break;
        case Action::AddToCart:
            if ((this->cart_.size() < this->max_cart_) || (this->max_cart_ == 0 && random_number % CLIENT_L_OUT_OF < CLIENT_L_CHANCE))
                this->set_action(Action::PickProduct);
            else
                this->set_action(Action::Leave);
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

template <typename T>
void Client<T>::pick_desired_product(const std::shared_ptr<Product> &product)
{
    // TODO write function
    // validate_ptr(product);
    this->desired_product_ = product;
}

template <typename T>
void Client<T>::go_to(const Section &location) noexcept
{
    this->location_ = location;
}

template <typename T>
void Client<T>::add_to_cart(std::shared_ptr<Product> product) noexcept
{
    this->cart_.push_back(std::move(product));
}

template <typename T>
std::shared_ptr<Product> Client<T>::pop_cart()
{
    auto val = std::move(cart_[cart_.size() - 1]);
    this->cart_.pop_back();
    return val;
}
