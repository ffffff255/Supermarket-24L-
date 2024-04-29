#include "product.hpp"
#pragma once
class HygieneProduct : public Product
{
public:
    using Product::Product;
    unsigned int get_brutto_price() const;
    Location get_location() const;
};