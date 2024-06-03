#pragma once
#include "client.hpp"
#define SCROOGE_CLIENT_P_CHANCE 4 // chance to check price

template <typename T = uint_fast32_t>
class ScroogeClient : public Client<T>
{
public:
    ScroogeClient(const std::string &name, const std::string &surname, const uint_fast8_t &max_cart = 0, const bool &wants_invoice = false);
    void pick_action(const T &random_number);
};
template <typename T>
ScroogeClient<T>::ScroogeClient(const std::string &name, const std::string &surname, const uint_fast8_t &max_cart, const bool &wants_invoice) : Client<T>(name, surname, max_cart, wants_invoice)
{
}

template <typename T>
void ScroogeClient<T>::pick_action(const T &random_number)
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
            if (random_number % CLIENT_P_OUT_OF < SCROOGE_CLIENT_P_CHANCE)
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