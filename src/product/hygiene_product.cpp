#include "hygiene_product.hpp"

Location HygieneProduct::get_location() const noexcept
{
    return Location::Hygiene;
}

unsigned int HygieneProduct::get_brutto_price() const noexcept
{
    return (this->price * 123) / 100;
}

HygieneProduct::HygieneProduct(const std::string &name, const unsigned int &price) : Product(name, price) {}