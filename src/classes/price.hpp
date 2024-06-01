#pragma once
#include <ostream>
#include "output.hpp"
// class for formatting price display in << operations
class Price
{
private:
    unsigned int val;
public:
    Price(const unsigned int &value);
    const unsigned int &value() const noexcept;
    void set_value(const unsigned int &new_value) noexcept;
    friend std::ostream& operator<<(std::ostream& os, const Price &price);
};