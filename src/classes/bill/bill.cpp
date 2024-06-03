#include "bill.hpp"

inline void Bill::add_product(std::shared_ptr<Product> product) noexcept
{
    this->products_.push_back(std::move(product));
}

unsigned int Bill::calculate_brutto_sum() const noexcept
{
    unsigned int sum = 0;
    for (const auto &product : products_)
    {
        sum += product->brutto_price().value();
    }
    return sum;
}

unsigned int Bill::calculate_netto_sum() const noexcept
{
    unsigned int sum = 0;
    for (const auto &product : products_)
    {
        sum += product->netto_price().value();
    }
    return sum;
}

inline unsigned int Bill::calculate_vat_sum() const noexcept
{
    return this->calculate_brutto_sum() - this->calculate_netto_sum();
}