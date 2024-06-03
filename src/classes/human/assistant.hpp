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
    std::shared_ptr<std::vector<std::unique_ptr<Client<T>>>> roaming_clients_;
    std::shared_ptr<ClientQueue<T>> lost_souls_;

public:
    Assistant(const std::string &name, const std::string &surname, const std::shared_ptr<ClientQueue<T>> &help_q, const std::shared_ptr<std::vector<std::unique_ptr<Client<T>>>> &roaming_clients);
    void work(const std::shared_ptr<Output> &output = nullptr) override;
    operator std::string() const noexcept;
};

template <typename T>
Assistant<T>::Assistant(const std::string &name, const std::string &surname, const std::shared_ptr<ClientQueue<T>> &help_q, const std::shared_ptr<std::vector<std::unique_ptr<Client<T>>>> &roaming_clients) : Employee(name, surname)
{

    if (help_q == nullptr)
        throw NullPtrError(std::format("{} received a null client queue ptr", std::string(*this)));
    if (roaming_clients == nullptr)
    {
        throw NullPtrError(std::format("{} received a null client queue ptr", std::string(*this)));
    }
    this->help_queue_ = help_q;
    this->roaming_clients_ = roaming_clients;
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
    if (this->help_queue_->size() > 0)
    {
        auto client = std::move(this->help_queue_->front());
        this->help_queue_->pop();
        *output << std::format("{} answered a question asked by {}", std::string(*this), std::string(*client));
        this->roaming_clients_->push_back(std::move(client));
    }
}