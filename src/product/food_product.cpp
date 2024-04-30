#include "food_product.hpp"
Location FoodProduct::get_location() const
{
    return Location::Food;
}
unsigned int FoodProduct::get_brutto_price() const
{
    return (this->price * 100) / 100;
}
FoodProduct::FoodProduct(const std::string &name, const unsigned int &price) : Product(name, price) {}