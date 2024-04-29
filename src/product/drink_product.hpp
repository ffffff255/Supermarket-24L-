#include "product.hpp"
#pragma once
class DrinkProduct : public Product
{
private:
    // Volume in ml
    unsigned int volume;

public:
    using Product::Product;
    unsigned int get_brutto_price() const;
    Location get_location() const;
};