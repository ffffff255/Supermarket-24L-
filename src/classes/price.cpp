#include <format>
#include "price.hpp"
#define CURRENCY_SYMBOL "$$$"

Price::Price(const unsigned int &value) noexcept : value_{value} {}

const unsigned int &Price::value() const noexcept
{
    return this->value_;
}

void Price::set_value(const unsigned int &new_value) noexcept
{
    this->value_ = new_value;
}

Price::operator std::string() const noexcept
{
    return std::format("{}.{:0>2}{}", this->value_ / 100, this->value_ % 100, CURRENCY_SYMBOL);
}

Price Price::operator-(const Price &rhs) const noexcept
{
    auto ret_val = *this;
    return ret_val -= rhs;
}

Price &Price::operator-=(const Price &rhs) noexcept
{
    this->value_ -= rhs.value();
    return *this;
}

Price Price::operator+(const Price &rhs) const noexcept
{
    auto ret_val = *this;
    return ret_val += rhs;
}

Price &Price::operator+=(const Price &rhs) noexcept
{
    this->value_ += rhs.value();
    return *this;
}