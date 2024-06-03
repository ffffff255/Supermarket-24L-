#pragma once
#include <memory>
#include <vector>
#include "../product.hpp"
#include "../price.hpp"
class Bill
{
protected:
    std::vector<std::shared_ptr<Product>> products_;

public:
    Bill() noexcept = default;
    void add_product(std::shared_ptr<Product> product) noexcept;
    Price calculate_brutto_sum() const noexcept;
    Price calculate_netto_sum() const noexcept;
    Price calculate_vat_sum() const noexcept;
    virtual ~Bill() = default;
};