#pragma once
#include "client.hpp"

#define SCROOGE_Q U8P(0, 1) // scrooge client chance to ask questions
#define SCROOGE_P U8P(1, 1) // scrooge client chance to check price
#define SCROOGE_A U8P(1, 3) // scrooge client chance to add another product if max_cart == 0

template <typename T = uint_fast32_t>
class ScroogeClient : public Client<T>
{
public:
    ScroogeClient(const std::string &name, const std::string &surname, const uint_fast8_t &max_cart = 0, const bool &wants_invoice = false);
    void pick_action(const T &random_number) override;
};

template <typename T>
ScroogeClient<T>::ScroogeClient(const std::string &name, const std::string &surname, const uint_fast8_t &max_cart, const bool &wants_invoice)
    : Client<T>(name, surname, max_cart, wants_invoice) {}

template <typename T>
void ScroogeClient<T>::pick_action(const T &random_number)
{
    this->pick_action_(random_number, SCROOGE_Q, SCROOGE_P, SCROOGE_A);
}