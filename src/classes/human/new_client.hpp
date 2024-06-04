#pragma once
#include "client.hpp"

#define NEW_Q U8P(3, 5) // new client chance to ask questions
#define NEW_P U8P(3, 5) // new client chance to check price
#define NEW_A U8P(3, 4) // new client chance to add another product if max_cart == 0

template <typename T = uint_fast32_t>
class NewClient : public Client<T>
{
public:
    NewClient(const std::string &name, const std::string &surname, const uint_fast8_t &max_cart = 0, const bool &wants_invoice = false);
    void pick_action(const T &random_number) override;
};

template <typename T>
NewClient<T>::NewClient(const std::string &name, const std::string &surname, const uint_fast8_t &max_cart, const bool &wants_invoice)
    : Client<T>(name, surname, max_cart, wants_invoice) {}

template <typename T>
void NewClient<T>::pick_action(const T &random_number)
{
    this->pick_action_(random_number, NEW_Q, NEW_P, NEW_A);
}