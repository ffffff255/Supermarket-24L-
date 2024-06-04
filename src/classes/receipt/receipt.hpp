#pragma once
#include <memory>
#include <vector>
#include "../product.hpp"
#include "../price.hpp"

class Receipt
{
protected:
    std::vector<std::shared_ptr<Product>> products_;

public:
    Receipt() noexcept = default;
    void add_product(std::shared_ptr<Product> product);
    Price calculate_brutto_sum() const noexcept;
    Price calculate_netto_sum() const noexcept;
    Price calculate_vat_sum() const noexcept;
    virtual ~Receipt() = default;
};