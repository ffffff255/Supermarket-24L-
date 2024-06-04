#pragma once
#include <format>
#include "../register.hpp"
#include "../bill/invoice.hpp"
#include "employee.hpp"

enum class CashierActions
{
    Nothing,
    ScanProduct,
    AcceptNewClient,
    GiveBill
};
uint_fast8_t time(const CashierActions &action)
{
    switch (action)
    {
    case CashierActions::ScanProduct:
        return 0;
    case CashierActions::AcceptNewClient:
        return 1;
    case CashierActions::GiveBill:
        return 1;
    default:
        return 0;
    }
}

template <typename T = uint_fast32_t>
class Cashier : public Employee
{
private:
    std::shared_ptr<Register<T>> reg_;
    std::unique_ptr<Client<T>> current_client_;
    std::unique_ptr<Bill> current_bill_;
    void scan_product(const std::shared_ptr<Output> &output);
    void accept_new_client(const std::shared_ptr<Output> &output);
    void give_bill(const std::shared_ptr<Output> &output);
    CashierActions current_action_;
    void set_action(const CashierActions &action);

public:
    Cashier(const std::string &name, const std::string &surname, const std::shared_ptr<Register<T>> &reg);
    void work(const std::shared_ptr<Output> &output = nullptr) override;
    CashierActions current_action() const;
    operator std::string() const noexcept;
    ~Cashier() noexcept;
};
template <typename T>
void Cashier<T>::set_action(const CashierActions &action)
{
    this->action_time_ = time(action);
    this->current_action_ = action;
}

template <typename T>
Cashier<T>::Cashier(const std::string &name, const std::string &surname, const std::shared_ptr<Register<T>> &reg) : Employee(name, surname), current_action_{CashierActions::Nothing}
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
CashierActions Cashier<T>::current_action() const
{
    return this->current_action_;
}

template <typename T>
inline Cashier<T>::operator std::string() const noexcept
{
    return std::format("Cashier {} {} [{}]", this->name_, this->surname_, this->id_);
}

template <typename T>
void Cashier<T>::scan_product(const std::shared_ptr<Output> &output)
{
    auto current_product{current_client_->pop_cart()};
    current_bill_->add_product(current_product);
    if (output != nullptr)
    {
        *output << std::format("{} scanned {} at their register for {}\n", std::string(*this), std::string(*current_product), std::string(*this->current_client_));
    }
}
template <typename T>
void Cashier<T>::accept_new_client(const std::shared_ptr<Output> &output)
{
    if (!this->reg_->get_queue().empty())
    {
        this->current_client_ = std::move(this->reg_->get_queue().front());
        this->reg_->get_queue().pop();
        if (current_client_->wants_invoice())
        {
            this->current_bill_ = std::make_unique<Invoice>(this->current_client_->id());
        }
        else
        {
            this->current_bill_ = std::make_unique<Bill>();
        }
        if (output != nullptr)
        {
            *output << std::format("{} started handling {} at their register\n", std::string(*this), std::string(*this->current_client_));
        }
    }
}
template <typename T>
void Cashier<T>::give_bill(const std::shared_ptr<Output> &output)
{
    if (output != nullptr)
    {
        *output << std::format("{} left the register with {} of {}\n", std::string(*this->current_client_),
                               (this->current_client_->wants_invoice()) ? "an invoice" : "a bill", std::string(this->current_bill_->calculate_brutto_sum()));
    }
    this->reg_->add_bill(std::move(this->current_bill_));
    this->current_client_.reset();
    this->set_action(CashierActions::AcceptNewClient);
}
template <typename T>
void Cashier<T>::work(const std::shared_ptr<Output> &output)
{
    if (this->action_completed())
    {
        switch (this->current_action_)
        {
            // Initialize with nothing, but if there's a client instantly, change to accept client
        case CashierActions::Nothing:
            if (this->reg_->get_queue().empty())
            {
                break;
            }
            this->set_action(CashierActions::AcceptNewClient);
        case CashierActions::AcceptNewClient:
            accept_new_client(output);
            break;
        case CashierActions::ScanProduct:
            this->scan_product(output);
            break;
        case CashierActions::GiveBill:
            give_bill(output);
            break;
        default:
            break;
        }
        if (this->current_client_ != nullptr)
        {
            if (!current_client_->cart_empty())
            {
                this->set_action(CashierActions::ScanProduct);
            }
            else
            {
                this->set_action(CashierActions::GiveBill);
            }
        }
        else if (!this->reg_->get_queue().empty())
        {
            this->set_action(CashierActions::AcceptNewClient);
        }
    }
    else
    {
        --this->action_time_;
        if (output != nullptr)
        {
            switch (this->current_action_)
            {
            case CashierActions::AcceptNewClient:
                if (current_client_ != nullptr)
                    *output << std::format("{} is handling {} at a register\n", std::string(*this), std::string(*this->current_client_));
                break;
            case CashierActions::ScanProduct:
                *output << std::format("{} is scanning a product at their register for {}\n", std::string(*this), std::string(*this->current_client_));
                break;
            case CashierActions::GiveBill:
                *output << std::format("{} is giving the {} to {}\n", std::string(*this), (this->current_client_->wants_invoice()?"invoice":"bill"),std::string(*this->current_client_));
                break;
            default:
                break;
            }
        }
    }
}