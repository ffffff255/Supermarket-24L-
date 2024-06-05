#pragma once
#include <format>
#include <stack>
#include <queue>
#include <list>
#include <memory>
#include "../errors.hpp"
#include "../product.hpp"
#include "../actions/client_action.hpp"
#include "human.hpp"

using U8P = std::pair<uint_fast8_t, uint_fast8_t>;
#define BASE_Q U8P(1, 5) // base client chance to ask questions
#define BASE_P U8P(2, 5) // base client chance to check price
#define BASE_A U8P(4, 5) // base client chance to add another product if max_cart == 0

template <typename T = uint_fast32_t>
class Client : public Human
{
protected:
    const uint_fast8_t max_cart_;
    const bool wants_invoice_;
    Section location_;
    ClientAction current_action_;
    std::shared_ptr<Product> desired_product_;
    std::stack<std::shared_ptr<Product>> cart_;
    void pick_action_(const T &random_number, const U8P &q_chance, const U8P &p_chance, const U8P &a_chance);

public:
    Client(const std::string &name, const std::string &surname, const uint_fast8_t &max_cart = 0, const bool &wants_invoice = false);
    const uint_fast8_t &shopping_list_length() const noexcept;
    const bool &wants_invoice() const noexcept;
    const Section &current_location() const noexcept;
    const ClientAction &current_action() const noexcept;
    const std::shared_ptr<Product> &desired_product() const noexcept;
    const std::stack<std::shared_ptr<Product>> &cart() const noexcept;
    void set_action(const ClientAction &action) noexcept;
    bool cart_empty() const noexcept;
    void pick_desired_product(const std::shared_ptr<Product> &product);
    void go_to(const Section &location) noexcept;
    void add_to_cart(std::shared_ptr<Product> product) noexcept;
    std::shared_ptr<Product> pop_cart();
    virtual void pick_action(const T &random_number);
    virtual operator std::string() const noexcept;
    virtual ~Client() = default;
};

template <typename T = uint_fast32_t>
using ClientQueue = std::queue<std::unique_ptr<Client<T>>>;
template <typename T = uint_fast32_t>
using ClientList = std::list<std::unique_ptr<Client<T>>>;

template <typename T>
inline void Client<T>::set_action(const ClientAction &action) noexcept
{
    this->current_action_ = action;
    this->action_time_ = time(action);
}

template <typename T>
void Client<T>::pick_action_(const T &random_number, const U8P &q_chance, const U8P &p_chance, const U8P &a_chance)
{
    if (this->action_completed())
    {
        switch (this->current_action_)
        {
        case ClientAction::PickProduct:
            if (this->location_ != this->desired_product_->section())
            {
                if (random_number % q_chance.second < q_chance.first)
                {
                    this->set_action(ClientAction::AskQuestion);
                    break;
                }
                // else go next, to the completed AskQuestion case
            }
            else // they're already at the product's location
            {
                goto already_there; // kind of a very special case
                // alternative, if goto is bad practice:
                // this->current_action_ = ClientAction::GoToLocation;
                // this->pick_action(random_number); // effectively jump to the GoToLocation case
                //++(this->action_time_); // prevent doubled decrementation
            }
        case ClientAction::AskQuestion:
            this->set_action(ClientAction::GoToLocation);
            break;
        case ClientAction::GoToLocation:
        already_there:
            if (random_number % p_chance.second < p_chance.first)
            {
                this->set_action(ClientAction::CheckPrice);
                break;
            }
            // else go next, to the completed CheckPrice case
        case ClientAction::CheckPrice:
            this->set_action(ClientAction::AddToCart);
            break;
        case ClientAction::AddToCart:
            if (!(this->cart_.size() < this->max_cart_) || (this->max_cart_ == 0 && random_number % a_chance.second < a_chance.first))
            {
                this->set_action(ClientAction::Leave);
                break;
            }
            // else continue picking products
        default: // case Enter, or Leave if that somehow happens
            this->set_action(ClientAction::PickProduct);
            break;
        }
    }
    --this->action_time_;
}

template <typename T>
Client<T>::Client(const std::string &name, const std::string &surname,
                  const uint_fast8_t &max_cart, const bool &wants_invoice) : Human(name, surname),
                                                                             max_cart_{max_cart}, wants_invoice_{wants_invoice},
                                                                             location_{Section::Entrance}, current_action_{ClientAction::Enter} {}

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
inline const ClientAction &Client<T>::current_action() const noexcept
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
        throw EmptyCartError(std::format("Attempted to pop {}'s empty cart", std::string(*this)));
    auto product = std::move(this->cart_.top());
    this->cart_.pop();
    return product;
}

template <typename T>
inline void Client<T>::pick_action(const T &random_number)
{
    this->pick_action_(random_number, BASE_Q, BASE_P, BASE_A);
}

template <typename T>
inline Client<T>::operator std::string() const noexcept
{
    return std::format("Client {} {} [{}]", this->name_, this->surname_, this->id_);
}