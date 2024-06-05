#include <format>
#include "errors.hpp"
#include "vat.hpp"

std::istream &operator>>(std::istream &is, VAT &tax)
{
    char category;
    is >> category;
    switch (category)
    {
    case 'A':
        tax = VAT::A;
        return is;
    case 'B':
        tax = VAT::B;
        return is;
    case 'C':
        tax = VAT::C;
        return is;
    case 'D':
        tax = VAT::D;
        return is;
    default:
        throw InputStreamError(std::format("Invalid VAT input: \"{}\"", category));
    }
}