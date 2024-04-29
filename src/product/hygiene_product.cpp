#include "hygiene_product.hpp"
Location HygieneProduct::get_location() const
{
    return Location::Hygiene;
}
unsigned int HygieneProduct::get_brutto_price() const
{
    return (this->price * 123) / 100;
}