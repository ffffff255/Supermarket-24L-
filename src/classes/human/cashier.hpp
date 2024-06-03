#pragma once
#include <format>
#include "../register.hpp"
#include "../bill/receipt.hpp"
#include "../bill/invoice.hpp"
#include "employee.hpp"

template <typename T = uint_fast32_t>
class Cashier : public Employee
{
private:
    std::shared_ptr<Register<T>> reg_;
    std::unique_ptr<Client<T>> current_client_;
    std::unique_ptr<Bill> current_bill_;

public:
    Cashier(const std::string &name, const std::string &surname, const std::shared_ptr<Register<T>> &reg);
    void work(const std::shared_ptr<Output> &output = nullptr) override;
    operator std::string() const noexcept;
};

template <typename T>
Cashier<T>::Cashier(const std::string &name, const std::string &surname, const std::shared_ptr<Register<T>> &reg) : Employee(name, surname)
{
    if (reg == nullptr)
        throw NullPtrError(std::format("{} received a null register ptr", std::string(*this)));
    this->reg_ = reg;
}

template <typename T>
inline Cashier<T>::operator std::string() const noexcept
{
    return std::format("Cashier {} {} [{}]", this->name_, this->surname_, this->id_);
}
template <typename T>
void Cashier<T>::work(const std::shared_ptr<Output> &output)
{
    if (this->reg_->is_open())
    {
        if (!this->reg_->get_queue().empty())
        {
            // TODO queue has to be shared pointers, we can't move the client out of it unless we
            if (this->current_client_ == nullptr)
            {
                this->current_client_ = std::move(this->reg_->get_queue().front());
                this->reg_->get_queue().pop();
                if (current_client_->wants_invoice())
                {
                    this->current_bill_ = std::make_unique<Invoice>(Invoice());
                }
                else
                {
                    this->current_bill_ = std::make_unique<Receipt>(Receipt());
                }
                *output << std::format("{} started handling {} at a register", std::string(*this), std::string(*current_client_));
            }
            else
            {
                auto current_product = current_client_->pop_cart();
                if (current_product != nullptr)
                {
                    current_bill_->add_product(current_product);
                    *output << std::format("{} scanned {} at a register for {}", std::string(*this), std::string(*current_product), std::string(*current_client_));
                }
                else
                {
                    *output << std::format("{} left the register with a bill of {}", std::string(*current_client_), std::string(current_bill_->calculate_brutto_sum()));
                    this->reg_->add_bill(std::move(current_bill_));
                    this->current_client_.reset();
                }
            }
        }
    }
}