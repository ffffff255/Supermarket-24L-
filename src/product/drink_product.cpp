#include "drink_product.hpp"
Location DrinkProduct::get_location() const
{
    return Location::Drinks;
}
unsigned int DrinkProduct::get_brutto_price() const
{
    return (this->price * 108) / 100;
}