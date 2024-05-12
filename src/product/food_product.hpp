#include "product.hpp"
#pragma once

class FoodProduct : public Product
{
public:
    FoodProduct(const std::string &name, const unsigned int &price);
    unsigned int get_brutto_price() const noexcept;
    Location get_location() const noexcept;
};