#include "snack_product.hpp"
Location SnackProduct::get_location() const
{
    return Location::Snacks;
}
unsigned int SnackProduct::get_brutto_price() const
{
    return (this->price * 123) / 100;
}
SnackProduct::SnackProduct(const std::string &name, const unsigned int &price) : Product(name, price) {}