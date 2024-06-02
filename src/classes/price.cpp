#include <format>
#include "price.hpp"

Price::Price(const unsigned int &value) : value_{value} {}

const unsigned int &Price::value() const noexcept
{
    return this->value_;
}

void Price::set_value(const unsigned int &new_value) noexcept
{
    this->value_ = new_value;
}

std::ostream &operator<<(std::ostream &os, const Price &price)
{
    return os << std::format("{}.{:0>2}", price.value() / 100, price.value() % 100);
}
namespace std
{
    std::string to_string(const Price &price)
    {
        return std::format("{}.{:0>2}", price.value() / 100, price.value() % 100);
    }
}
