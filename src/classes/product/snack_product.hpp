#pragma once
#include "product.hpp"

class SnackProduct : public Product
{
public:
    SnackProduct(const std::string &name, const unsigned int &price);
    unsigned int get_brutto_price() const noexcept;
    Location get_location() const noexcept;
};