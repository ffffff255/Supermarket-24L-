#pragma once
#include <memory>
#include <deque>
#include "../product.hpp"
#include "../price.hpp"

using ReceiptContents = std::deque<std::shared_ptr<Product>>;

class Receipt
{
protected:
    ReceiptContents products_;

public:
    Receipt() noexcept = default;
    void add_product(std::shared_ptr<Product> product);
    Price calculate_brutto_sum() const noexcept;
    Price calculate_netto_sum() const noexcept;
    Price calculate_vat_sum() const noexcept;
    virtual ~Receipt() = default;
};