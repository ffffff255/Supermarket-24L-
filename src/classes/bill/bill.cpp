#include "../errors.hpp"
#include "bill.hpp"

void Bill::add_product(std::shared_ptr<Product> product) noexcept
{
    if (product == nullptr)
        throw NullPtrError("A bill received a null product ptr");
    this->products_.push_back(std::move(product));
}

Price Bill::calculate_brutto_sum() const noexcept
{
    unsigned int sum = 0;
    for (const auto &product : products_)
    {
        sum += product->brutto_price().value();
    }
    return Price(sum);
}

Price Bill::calculate_netto_sum() const noexcept
{
    unsigned int sum = 0;
    for (const auto &product : products_)
    {
        sum += product->netto_price().value();
    }
    return Price(sum);
}

Price Bill::calculate_vat_sum() const noexcept
{
    return this->calculate_brutto_sum() - this->calculate_netto_sum();
}