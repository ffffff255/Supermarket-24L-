#include "product.hpp"

void Product::validate_name(const std::string &name)
{
    if (name.empty()) throw std::invalid_argument("Name cannot be empty");
}

Product::Product(const std::string &name, const unsigned int &price)
{
    validate_name(name);
    this->name = name;
    this->price = price;
}

void Product::set_name(const std::string &name)
{
    validate_name(name);
    this->name = name;
}

const std::string &Product::get_name() const noexcept
{
    return this->name;
}

void Product::set_price(const unsigned int &price) noexcept
{
    this->price = price;
}

const unsigned int &Product::get_netto_price() const noexcept
{
    return this->price;
}

unsigned int Product::get_brutto_price() const noexcept
{
    return this->price;
}

Location Product::get_location() const noexcept
{
    return Location::Unspecified;
}

unsigned int Product::get_vat_ammount() const noexcept
{
    return this->get_brutto_price() - this->get_netto_price();
}

std::ostream &operator<<(std::ostream &os, const Location &location)
{
    switch (location)
    {
    case Location::Snacks:
        os << "Snacks";
        break;
    case Location::Hygiene:
        os << "Hygiene";
        break;
    case Location::Drinks:
        os << "Drinks";
        break;
    case Location::Food:
        os << "Food";
        break;
    case Location::Unspecified:
        os << "Unspecified";
        break;
    case Location::ServicePoint:
        os << "ServicePoint";
        break;
    case Location::Outside:
        os << "Outside";
        break;
    }
    return os;
}

std::ostream &operator<<(std::ostream &os, const Product &product)
{
    os << product.get_name() << " " << product.get_location() << " " << product.get_brutto_price();
    return os;
}

bool Product::operator==(const Product &rh) const noexcept
{
    return this->name == rh.get_name() && this->get_brutto_price() == rh.get_brutto_price() && this->get_location() == rh.get_location();
}
