#pragma once
#include <ostream>
// class for formatting price display in << operations
class Price
{
private:
    unsigned int value_;

public:
    Price(const unsigned int &value);
    const unsigned int &value() const noexcept;
    void set_value(const unsigned int &new_value) noexcept;
    friend std::ostream &operator<<(std::ostream &os, const Price &price);
    bool operator==(const Price &rhs) const noexcept = default;
};
namespace std
{
    string to_string(const Price &price);
}
