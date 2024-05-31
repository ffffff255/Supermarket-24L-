#pragma once
#include "product.hpp"

class DrinkProduct : public Product
{
public:
    DrinkProduct(const std::string &name, const unsigned int &price);
    unsigned int get_brutto_price() const noexcept;
    Location get_location() const noexcept;
};