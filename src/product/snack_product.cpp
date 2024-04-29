#include "snack_product.hpp"
Location SnackProduct::get_location() const
{
    return Location::Snacks;
}
unsigned int SnackProduct::get_brutto_price() const
{
    return (this->price * 123) / 100;
}