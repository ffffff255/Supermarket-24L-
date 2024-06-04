#pragma once
#include <format>
#include "../register.hpp"
#include "../receipt/invoice.hpp"
#include "../actions/cashier_action.hpp"
#include "employee.hpp"

template <typename T = uint_fast32_t>
class Cashier : public Employee
{
private:
    std::shared_ptr<Register<T>> reg_;
    std::unique_ptr<Client<T>> current_client_;
    std::unique_ptr<Receipt> current_receipt_;
    CashierAction current_action_;
    void set_action_(const CashierAction &action) noexcept;
    void accept_new_client_(const std::shared_ptr<Output> &output);
    void scan_product_(const std::shared_ptr<Output> &output);
    void give_receipt_(const std::shared_ptr<Output> &output) noexcept;

public:
    Cashier(const std::string &name, const std::string &surname, const std::shared_ptr<Register<T>> &reg);
    ~Cashier() noexcept;
    const CashierAction &current_action() const;
    void work(const std::shared_ptr<Output> &output = nullptr) override;
    operator std::string() const noexcept;
};

template <typename T>
inline void Cashier<T>::set_action_(const CashierAction &action) noexcept
{
    this->action_time_ = time(action);
    this->current_action_ = action;
}

template <typename T>
inline void Cashier<T>::accept_new_client_(const std::shared_ptr<Output> &output)
{
    this->current_client_ = std::move(this->reg_->get_queue().front());
    if (this->current_client_ == nullptr)
        throw NullPtrError(std::format("{} received a null client ptr", std::string(*this)));
    this->reg_->get_queue().pop();
    if (current_client_->wants_invoice())
        this->current_receipt_ = std::make_unique<Invoice>(this->current_client_->id());
    else
        this->current_receipt_ = std::make_unique<Receipt>();
    if (output != nullptr)
        *output << std::format("{} started handling {} at their register\n", std::string(*this), std::string(*this->current_client_));
}

template <typename T>
inline void Cashier<T>::scan_product_(const std::shared_ptr<Output> &output)
{
    auto current_product{this->current_client_->pop_cart()};
    if (current_product == nullptr)
        throw NullPtrError(std::format("{} received a null product ptr", std::string(*this)));
    if (output != nullptr)
        *output << std::format("{} scanned {} at their register for {}\n", std::string(*this), std::string(*current_product), std::string(*this->current_client_));
    this->current_receipt_->add_product(std::move(current_product));
}

template <typename T>
inline void Cashier<T>::give_receipt_(const std::shared_ptr<Output> &output) noexcept
{
    if (output != nullptr)
        *output << std::format("{} left the register with {} of {}\n", std::string(*this->current_client_),
                               (this->current_client_->wants_invoice()) ? "an invoice" : "a receipt", std::string(this->current_receipt_->calculate_brutto_sum()));
    this->reg_->add_receipt(std::move(this->current_receipt_));
    this->current_client_.reset();
}

template <typename T>
Cashier<T>::Cashier(const std::string &name, const std::string &surname, const std::shared_ptr<Register<T>> &reg) : Employee(name, surname), current_action_{CashierAction::Nothing}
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
inline const CashierAction &Cashier<T>::current_action() const
{
    return this->current_action_;
}

template <typename T>
void Cashier<T>::work(const std::shared_ptr<Output> &output)
{
    if (this->action_completed())
    {
        switch (this->current_action_)
        {
        case CashierAction::Nothing:
            if (this->reg_->get_queue().empty())
            {
                this->set_action_(CashierAction::Nothing);
                return; // avoid decrementation of action time
            }
            this->set_action_(CashierAction::AcceptNewClient);
            break;
        case CashierAction::AcceptNewClient:
            this->accept_new_client_(output);
            this->set_action_(CashierAction::ScanProduct);
            break;
        case CashierAction::ScanProduct:
            this->scan_product_(output);
            if (current_client_->cart_empty())
                this->set_action_(CashierAction::GiveReceipt);
            else
                this->set_action_(CashierAction::ScanProduct);
            break;
        case CashierAction::GiveReceipt:
            this->give_receipt_(output);
            if (this->reg_->get_queue().empty())
            {
                this->set_action_(CashierAction::Nothing);
                return; // avoid decrementation of action time
            }
            this->set_action_(CashierAction::AcceptNewClient);
        }
    }
    else
    {
        if (output != nullptr)
        {
            switch (this->current_action_)
            {
            case CashierAction::ScanProduct:
                *output << std::format("{} is scanning a product at their register for {}\n", std::string(*this), std::string(*this->current_client_));
                break;
            case CashierAction::GiveReceipt:
                *output << std::format("{} is waiting for {} to pay up\n", std::string(*this), std::string(*this->current_client_));
                break;
            default:
                break;
            }
        }
    }
    --this->action_time_;
}

template <typename T>
inline Cashier<T>::operator std::string() const noexcept
{
    return std::format("Cashier {} {} [{}]", this->name_, this->surname_, this->id_);
}
