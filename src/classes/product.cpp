#include <format>
#include "product.hpp"
#define CURRENCY_SYMBOL "$"

void Product::validate_name_(const std::string &name)
{
    if (name.empty())
        throw std::invalid_argument("Name cannot be empty");
}

Product::Product(const Section &section, const std::string &name, const unsigned int &price, const VAT &tax = VAT::A) : section_{section}, price_{price}, tax_cat_{tax}
{
    validate_name_(name);
    this->name_ = name;
}

Product::Product(const Section &section, const std::string &name, const Price &price, const VAT &tax = VAT::A) : section_{section}, price_{price}, tax_cat_{tax}
{
    validate_name_(name);
    this->name_ = name;
}

const Section &Product::section() const noexcept
{
    return this->section_;
}

const std::string &Product::name() const noexcept
{
    return this->name_;
}

const VAT &Product::tax_category() const noexcept
{
    return this->tax_cat_;
}

void Product::set_section(const Section &new_section) noexcept
{
    this->section_ = new_section;
}

void Product::set_name(const std::string &name)
{
    validate_name_(name);
    this->name_ = name;
}

void Product::set_price(const unsigned int &price) noexcept
{
    this->price_ = price;
}

void Product::set_tax(const VAT &new_cat) noexcept
{
    this->tax_cat_ = new_cat;
}

Price Product::netto_price() const noexcept
{
    return this->price_;
}

Price Product::brutto_price() const noexcept
{
    return Price(this->price_.value() * static_cast<unsigned int>(this->tax_cat_) / 100);
}

Price Product::total_tax() const noexcept
{
    return Price(this->brutto_price().value() - this->price_.value());
}

std::ostream &operator<<(std::ostream &os, const Product &product)
{
    return os << std::to_string(product);
    // alternative version in case Section and Price don't format properly:
    // return os << product.section() << std::format(" Product \"{}\" (", product.name()) << product.brutto_price() << CURRENCY_SYMBOL << ')';
}
std::string std::to_string(const Product &product)
{
    return std::format("{} Product \"{}\" ({}{})", std::to_string(product.section()), product.name(), std::to_string(product.brutto_price()), CURRENCY_SYMBOL);
}