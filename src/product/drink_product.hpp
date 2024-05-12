#include "product.hpp"
#pragma once

class DrinkProduct : public Product
{
private:
    // Volume in ml
    unsigned int volume;

public:
    DrinkProduct(const std::string &name, const unsigned int &price);
    unsigned int get_brutto_price() const noexcept;
    Location get_location() const noexcept;
};