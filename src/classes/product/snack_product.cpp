#include "snack_product.hpp"

Location SnackProduct::get_location() const noexcept
{
    return Location::Snacks;
}

unsigned int SnackProduct::get_brutto_price() const noexcept
{
    return (this->price * 123) / 100;
}

SnackProduct::SnackProduct(const std::string &name, const unsigned int &price) : Product(name, price) {}