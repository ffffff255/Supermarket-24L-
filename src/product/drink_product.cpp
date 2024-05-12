#include "drink_product.hpp"

Location DrinkProduct::get_location() const noexcept
{
    return Location::Drinks;
}

unsigned int DrinkProduct::get_brutto_price() const noexcept
{
    return (this->price * 108) / 100;
}

DrinkProduct::DrinkProduct(const std::string &name, const unsigned int &price) : Product(name, price) {}