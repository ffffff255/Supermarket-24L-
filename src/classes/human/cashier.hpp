#pragma once
#include <format>
#include "../register.hpp"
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
    ~Cashier() noexcept;
};

template <typename T>
Cashier<T>::Cashier(const std::string &name, const std::string &surname, const std::shared_ptr<Register<T>> &reg) : Employee(name, surname)
{
    if (reg == nullptr)
        throw NullPtrError(std::format("{} received a null register ptr", std::string(*this)));
    this->reg_ = reg;
    this->reg_->open();
}
template <typename T>
Cashier<T>::~Cashier() noexcept
{
    this->reg_->close();
}

template <typename T>
inline Cashier<T>::operator std::string() const noexcept
{
    return std::format("Cashier {} {} [{}]", this->name_, this->surname_, this->id_);
}
template <typename T>
void Cashier<T>::work(const std::shared_ptr<Output> &output)
{
    if (this->current_client_ != nullptr)
    {
        auto current_product{current_client_->pop_cart()};
        if (current_product != nullptr)
        {
            current_bill_->add_product(current_product);
            if (output != nullptr)
            {
                *output << std::format("{} scanned {} at their register for {}", std::string(*this), std::string(*current_product), std::string(*current_client_));
            }
        }
        else
        {
            if (output != nullptr)
            {
                *output << std::format("{} left the register with {} of {}", std::string(*current_client_),
                                       (current_client_->wants_invoice()) ? "an invoice" : "a bill", std::string(current_bill_->calculate_brutto_sum()));
            }
            this->reg_->add_bill(std::move(current_bill_));
            this->current_client_.reset();
        }
    }
    else if (!this->reg_->get_queue().empty())
    {
        this->current_client_ = std::move(this->reg_->get_queue().front());
        this->reg_->get_queue().pop();
        if (current_client_->wants_invoice())
        {
            this->current_bill_ = std::make_unique<Invoice>();
        }
        else
        {
            this->current_bill_ = std::make_unique<Bill>();
        }
        if (output != nullptr)
        {
            *output << std::format("{} started handling {} at a register", std::string(*this), std::string(*current_client_));
        }
    }
}