#include "../product/product.hpp"
#include <memory>
#include <vector>
#pragma once
class Bill
{
protected:
    std::vector<std::shared_ptr<Product>> products;

public:
    Bill();
    void add_product(std::shared_ptr<Product> product);
    unsigned int calculate_brutto_sum() const;
    unsigned int calculate_netto_sum() const;
    unsigned int calculate_vat_sum() const;
    virtual ~Bill();
};