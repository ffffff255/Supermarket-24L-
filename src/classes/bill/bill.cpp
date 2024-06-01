#include "bill.hpp"

void Bill::add_product(std::unique_ptr<Product> product) noexcept
{
    this->products_.push_back(std::move(product));
}

unsigned int Bill::calculate_brutto_sum() const noexcept
{
    unsigned int sum = 0;
    for (const auto &product : products_)
    {
        sum += product->get_brutto_price();
    }
    return sum;
}

unsigned int Bill::calculate_netto_sum() const noexcept
{
    unsigned int sum = 0;
    for (const auto &product : products_)
    {
        sum += product->get_netto_price();
    }
    return sum;
}

unsigned int Bill::calculate_vat_sum() const noexcept
{
    return this->calculate_brutto_sum() - this->calculate_netto_sum();
}