#include <format>
#include "price.hpp"

inline Price::Price(const unsigned int &value) : value_{value} {}

inline const unsigned int &Price::value() const noexcept
{
    return this->value_;
}

inline void Price::set_value(const unsigned int &new_value) noexcept
{
    this->value_ = new_value;
}

inline Price::operator std::string() const noexcept
{
    return std::format("{}.{:0>2}", this->value_ / 100, this->value_ % 100);
}
