#include "../errors.hpp"
#include "receipt.hpp"

void Receipt::add_product(std::shared_ptr<Product> product)
{
    if (product == nullptr)
        throw NullPtrError("A receipt received a null product ptr");
    this->products_.push_back(std::move(product));
}

Price Receipt::calculate_brutto_sum() const noexcept
{
    Price sum{0};
    for (const auto &product : this->products_)
        sum += product->brutto_price();
    return sum;
}

Price Receipt::calculate_netto_sum() const noexcept
{
    Price sum{0};
    for (const auto &product : this->products_)
        sum += product->netto_price();
    return sum;
}

Price Receipt::calculate_vat_sum() const noexcept
{
    Price sum{0};
    for (const auto &product : this->products_)
        sum += product->total_tax();
    return sum;
}