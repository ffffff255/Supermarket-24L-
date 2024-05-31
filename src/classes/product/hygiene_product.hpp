#pragma once
#include "product.hpp"

class HygieneProduct : public Product
{
public:
    HygieneProduct(const std::string &name, const unsigned int &price);
    unsigned int get_brutto_price() const noexcept;
    Location get_location() const noexcept;
};