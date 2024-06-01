#include <format>
#include "price.hpp"

Price::Price(const unsigned int &value) : val{value} {}

const unsigned int &Price::value() const noexcept
{
    return this->val;
}

void Price::set_value(const unsigned int &new_value) noexcept
{
    this->val = new_value;
}

std::ostream &operator<<(std::ostream &os, const Price &price)
{
    os << std::format("{}.{:0>2}", price.value()/100, price.value()%100);
    return os;
}
