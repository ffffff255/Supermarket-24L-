#include <algorithm>
#include <format>
#include "../errors.hpp"
#include "storeman.hpp"

#define RESTOCK_TIME 3
#define RESTOCK_AMOUNT 5

Storeman::Storeman(const std::string &name, const std::string &surname, const std::shared_ptr<ProductStock> &products) : Employee(name, surname)
{
    if (products == nullptr)
        throw NullPtrError(std::format("{} received a null product stock ptr", std::string(*this)));
    this->product_stock_ = products;
    this->action_time_ = RESTOCK_TIME;
}

void Storeman::work(const std::shared_ptr<Output> &output)
{
    if (this->action_completed())
    {
        auto least = std::min_element(this->product_stock_->begin(), this->product_stock_->end(), [](const ProductEntry &lhs, const ProductEntry &rhs)
                                      { return lhs.second < rhs.second; });
        least->second += RESTOCK_AMOUNT;
        if (output != nullptr)
            *output << std::format("{} restocked {} by {} units\n", std::string(*this), std::string(*least->first), RESTOCK_AMOUNT);
        this->action_time_ = RESTOCK_TIME;
    }
    --this->action_time_;
}

Storeman::operator std::string() const noexcept
{
    return std::format("Storeman {} {} [{}]", this->name_, this->surname_, this->id_);
}
