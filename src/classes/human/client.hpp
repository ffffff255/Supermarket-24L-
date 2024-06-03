#pragma once
#include <format>
#include <stack>
#include <queue>
#include <memory>
#include "../errors.hpp"
#include "../action.hpp"
#include "human.hpp"
#define CLIENT_Q_CHANCE 1 // chance to ask questions
#define CLIENT_Q_OUT_OF 5
#define CLIENT_P_CHANCE 2 // chance to check price
#define CLIENT_P_OUT_OF 5
#define CLIENT_L_CHANCE 1 // chance to leave after adding a product to cart (only if max size is 0)
#define CLIENT_L_OUT_OF 4

template <typename T = uint_fast32_t>
class Client : public Human
{
protected:
    const uint_fast8_t max_cart_;
    const bool wants_invoice_;
    Section location_;
    Action current_action_;
    std::shared_ptr<Product> desired_product_;
    std::stack<std::shared_ptr<Product>> cart_;

public:
    Client(const std::string &name, const std::string &surname, const uint_fast8_t &max_cart = 0, const bool &wants_invoice = false);
    const uint_fast8_t &shopping_list_length() const noexcept;
    const bool &wants_invoice() const noexcept;
    const Section &current_location() const noexcept;
    const Action &current_action() const noexcept;
    const std::shared_ptr<Product> &desired_product() const noexcept;
    const std::stack<std::shared_ptr<Product>> &cart() const noexcept;
    bool cart_empty() const noexcept;
    virtual void pick_action(const T &random_number);
    void set_action(const Action &action) noexcept;
    void pick_desired_product(const std::shared_ptr<Product> &product);
    void go_to(const Section &location) noexcept;
    void add_to_cart(std::shared_ptr<Product> product) noexcept;
    std::shared_ptr<Product> pop_cart();
    virtual operator std::string() const noexcept;
    virtual ~Client() = default;
};

template <typename T = uint_fast32_t>
using ClientQueue = std::queue<std::unique_ptr<Client<T>>>;

template <typename T>
Client<T>::Client(const std::string &name, const std::string &surname, const uint_fast8_t &max_cart, const bool &wants_invoice) : Human(name, surname),
                                                                                                                                  max_cart_{max_cart}, wants_invoice_{wants_invoice},
                                                                                                                                  location_{Section::Entrance}, current_action_{Action::Enter} {}

template <typename T>
inline const uint_fast8_t &Client<T>::shopping_list_length() const noexcept
{
    return this->max_cart_;
}

template <typename T>
inline const bool &Client<T>::wants_invoice() const noexcept
{
    return this->wants_invoice_;
}

template <typename T>
inline const Section &Client<T>::current_location() const noexcept
{
    return this->location_;
}

template <typename T>
inline const Action &Client<T>::current_action() const noexcept
{
    return this->current_action_;
}

template <typename T>
inline const std::shared_ptr<Product> &Client<T>::desired_product() const noexcept
{
    return this->desired_product_;
}

template <typename T>
inline const std::stack<std::shared_ptr<Product>> &Client<T>::cart() const noexcept
{
    return this->cart_;
}

template <typename T>
inline bool Client<T>::cart_empty() const noexcept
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
        default: // case Enter, or Leave if that somehow happens
            this->set_action(Action::PickProduct);
            break;
        }
    }
    --(this->action_time_);
}

template <typename T>
inline void Client<T>::set_action(const Action &action) noexcept
{
    this->current_action_ = action;
    this->action_time_ = time(action);
}

template <typename T>
inline void Client<T>::pick_desired_product(const std::shared_ptr<Product> &product)
{
    if (product == nullptr)
        throw NullPtrError(std::format("{} received a null product ptr", std::string(*this)));
    this->desired_product_ = product;
}

template <typename T>
inline void Client<T>::go_to(const Section &location) noexcept
{
    this->location_ = location;
}

template <typename T>
inline void Client<T>::add_to_cart(std::shared_ptr<Product> product) noexcept
{
    this->cart_.push(std::move(product));
}

template <typename T>
inline std::shared_ptr<Product> Client<T>::pop_cart()
{
    if (this->cart_empty())
    {
        return nullptr;
    }
    auto product = std::move(this->cart_.top());
    this->cart_.pop();
    return product;
}

template <typename T>
inline Client<T>::operator std::string() const noexcept
{
    return std::format("Client {} {} [{}]", this->name_, this->surname_, this->id_);
}