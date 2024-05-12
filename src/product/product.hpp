#include <string>
#include <iostream>
#pragma once

enum class Location
{
    Snacks,
    Food,
    Hygiene,
    Drinks,
    Unspecified,
    ServicePoint,
    Outside,
};

std::ostream &operator<<(std::ostream &os, const Location &location);

class Product
{
private:
    static void validate_name(const std::string &name);

protected:
    unsigned int price;
    std::string name;

public:
    Product(const std::string &name, const unsigned int &price);
    virtual ~Product() = default;
    void set_price(const unsigned int &price) noexcept;
    void set_name(const std::string &name);
    const unsigned int &get_netto_price() const noexcept;
    unsigned int get_vat_ammount() const noexcept;
    const std::string &get_name() const noexcept;
    virtual unsigned int get_brutto_price() const noexcept;
    virtual Location get_location() const noexcept;
    friend std::ostream &operator<<(std::ostream &os, const Product &product);
    bool operator==(const Product &rh) const noexcept = default;
};