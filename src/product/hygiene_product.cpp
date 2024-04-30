#include "hygiene_product.hpp"
Location HygieneProduct::get_location() const
{
    return Location::Hygiene;
}
unsigned int HygieneProduct::get_brutto_price() const
{
    return (this->price * 123) / 100;
}
HygieneProduct::HygieneProduct(const std::string &name, const unsigned int &price) : Product(name, price) {}