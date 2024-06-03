#pragma once
#include <format>
#include "../errors.hpp"
#include "client.hpp"
#include "employee.hpp"

template <typename T = uint_fast32_t>
class Assistant : public Employee
{
private:
    std::shared_ptr<ClientQueue<T>> help_queue_;

public:
    Assistant(const std::string &name, const std::string &surname, const std::shared_ptr<ClientQueue<T>> &help_q);
    void work(const std::shared_ptr<Output> &output = nullptr) override;
    operator std::string() const noexcept;
};

template <typename T>
Assistant<T>::Assistant(const std::string &name, const std::string &surname, const std::shared_ptr<ClientQueue<T>> &help_q) : Employee(name, surname)
{
    if (help_q == nullptr)
        throw NullPtrError(std::format("{} received a null client queue ptr", std::string(*this)));
    this->help_queue_ = help_q;
}

template <typename T>
inline Assistant<T>::operator std::string() const noexcept
{
    return std::format("Assistant {} {} [{}]", this->name_, this->surname_, this->id_);
}
template <typename T>
void Assistant<T>::work(const std::shared_ptr<Output> &output)
{
    // TODO How do we move the client from lost souls back to roaming clients
    // this->help_queue_->front();
    // if (this->help_queue_->size() > 0)
    //     *output << std::format("{} is answering a question asked by \n", std::string(*this));
}