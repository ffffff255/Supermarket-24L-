#include "bill.hpp"
void Bill::add_product(std::shared_ptr<Product> product)
{
    this->products.push_back(product);
}
Bill::Bill()
{
}
Bill::~Bill() {}
unsigned int Bill::calculate_brutto_sum() const
{
    unsigned int sum = 0;
    for (auto &&product : products)
    {
        sum += product->get_brutto_price();
    }
    return sum;
}
unsigned int Bill::calculate_netto_sum() const
{
    unsigned int sum = 0;
    for (auto &&product : products)
    {
        sum += product->get_netto_price();
    }
    return sum;
}
unsigned int Bill::calculate_vat_sum() const
{
    return this->calculate_brutto_sum() - this->calculate_netto_sum();
}