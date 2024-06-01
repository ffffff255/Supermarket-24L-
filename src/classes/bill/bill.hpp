#pragma once
#include <memory>
#include <vector>
#include "../product.hpp"

class Bill
{
protected:
    std::vector<std::shared_ptr<Product>> products_;

public:
    Bill() noexcept = default;
    void add_product(std::shared_ptr<Product> product) noexcept;
    unsigned int calculate_brutto_sum() const noexcept;
    unsigned int calculate_netto_sum() const noexcept;
    unsigned int calculate_vat_sum() const noexcept;
    virtual ~Bill() = default;
};