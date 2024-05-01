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
    static void validate_name(std::string name);

protected:
    unsigned int price;
    std::string name;

public:
    Product(const std::string &name, const unsigned int &price);
    virtual ~Product();
    void set_price(const unsigned int &price);
    void set_name(const std::string &name);
    unsigned int get_netto_price() const;
    unsigned int get_vat_ammount() const;
    std::string get_name() const;
    virtual unsigned int get_brutto_price() const;
    virtual Location get_location() const;
    friend std::ostream &operator<<(std::ostream &os, const Product &product);
    bool operator==(const Product &rh) const;
};