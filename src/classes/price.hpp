#pragma once
#include <string>
#include <istream>

#define CURRENCY_SYMBOL '$'

// class for formatting price display
class Price
{
private:
    unsigned int value_;

public:
    Price(const unsigned int &value) noexcept;
    const unsigned int &value() const noexcept;
    void set_value(const unsigned int &new_value) noexcept;
    operator std::string() const noexcept;
    bool operator==(const Price &rhs) const noexcept = default;
    Price operator-(const Price &rhs) const noexcept;
    Price &operator-=(const Price &rhs) noexcept;
    Price operator+(const Price &rhs) const noexcept;
    Price &operator+=(const Price &rhs) noexcept;
};