#pragma once
#include <cstdint>
#include <istream>

enum class VAT : uint_fast8_t // VAT category, value is brutto % multiplier
{
    A = 123,
    B = 108,
    C = 105,
    D = 100
};

std::istream &operator>>(std::istream &is, VAT &tax);