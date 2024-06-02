#pragma once
#include <string>
#include <iostream>
#include "section.hpp"
#include "price.hpp"

enum class VAT : uint_fast8_t // VAT category, value is brutto % multiplier
{
    A = 123,
    B = 108,
    C = 105,
    D = 100
};

class Product
{
private:
    static void validate_name_(const std::string &name);
    Section section_;
    std::string name_;
    Price price_;
    VAT tax_cat_;

public:
    Product(const Section &section, const std::string &name, const unsigned int &price, const VAT &tax);
    Product(const Section &section, const std::string &name, const Price &price, const VAT &tax);
    const Section &section() const noexcept;
    const std::string &name() const noexcept;
    const VAT &tax_category() const noexcept;
    void set_section(const Section &new_section) noexcept;
    void set_name(const std::string &name);
    void set_price(const unsigned int &price) noexcept;
    void set_tax(const VAT &new_cat) noexcept;
    Price netto_price() const noexcept;
    Price brutto_price() const noexcept;
    Price total_tax() const noexcept;
    friend std::ostream &operator<<(std::ostream &os, const Product &product);
    bool operator==(const Product &rh) const noexcept = default;
    operator std::string() const;
};
// namespace std
// {
//     string to_string(const Product &product);
// }