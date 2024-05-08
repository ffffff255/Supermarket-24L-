#include "product.hpp"
void Product::validate_name(std::string name)
{
    if (name == "")
    {
        throw std::invalid_argument("name cannot be empty");
    }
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

std::string Product::get_name() const
{
    return this->name;
}

void Product::set_price(const unsigned int &price)
{
    this->price = price;
}

unsigned int Product::get_netto_price() const
{
    return this->price;
}
unsigned int Product::get_brutto_price() const
{
    return this->price;
}
Location Product::get_location() const
{
    return Location::Unspecified;
}
unsigned int Product::get_vat_ammount() const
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
    default:
        break;
    }
    return os;
}

bool Product::operator==(const Product &rh) const
{
    return this->get_brutto_price() == rh.get_brutto_price() && this->name == rh.get_name() && this->get_location() == rh.get_location();
}

std::ostream &operator<<(std::ostream &os, const Product &product)
{
    os << product.get_name() << " " << product.get_location() << " " << product.get_brutto_price();
    return os;
}

Product::~Product() {}
