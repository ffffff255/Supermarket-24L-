#pragma once
#include <format>
#include "../register.hpp"
#include "employee.hpp"

template <typename T = uint_fast32_t>
class Cashier : public Employee
{
private:
    std::shared_ptr<Register<T>> reg_;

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
void Cashier<T>::work(const std::shared_ptr<Output> &output) {}