#pragma once
#include <format>
#include "../errors.hpp"
#include "client.hpp"
#include "employee.hpp"

#define ANSWER_TIME 2

template <typename T = uint_fast32_t>
class Assistant : public Employee
{
private:
    std::shared_ptr<ClientQueue<T>> help_queue_;
    std::shared_ptr<ClientList<T>> roaming_clients_;

public:
    Assistant(const std::string &name, const std::string &surname, const std::shared_ptr<ClientQueue<T>> &help_q,
              const std::shared_ptr<ClientList<T>> &roaming_clients);
    void work(const std::shared_ptr<Output> &output = nullptr) override;
    operator std::string() const noexcept;
};

template <typename T>
Assistant<T>::Assistant(const std::string &name, const std::string &surname, const std::shared_ptr<ClientQueue<T>> &help_q,
                        const std::shared_ptr<ClientList<T>> &roaming_clients) : Employee(name, surname)
{
    if (help_q == nullptr)
        throw NullPtrError(std::format("{} received a null help queue ptr", std::string(*this)));
    if (roaming_clients == nullptr)
        throw NullPtrError(std::format("{} received a null roaming clients ptr", std::string(*this)));
    this->help_queue_ = help_q;
    this->roaming_clients_ = roaming_clients;
    this->action_time_ = ANSWER_TIME;
}

template <typename T>
void Assistant<T>::work(const std::shared_ptr<Output> &output)
{
    if (!this->help_queue_->empty())
    {
        if (this->action_completed())
        {
            auto client = std::move(this->help_queue_->front());
            if (client == nullptr)
                throw NullPtrError(std::format("{} received null client ptr", std::string(*this)));
            if (client->desired_product() == nullptr)
                throw NullPtrError(std::format("{} received {} with null desired product ptr", std::string(*this), std::string(*client)));
            this->help_queue_->pop();
            if (output != nullptr)
                *output << std::format("{} answered {} that {} is in the {} section\n", std::string(*this), std::string(*client),
                                       std::string(*(client->desired_product())), str(client->desired_product()->section()));
            this->roaming_clients_->push_back(std::move(client));
            this->action_time_ = ANSWER_TIME;
        }
        --this->action_time_;
    }
    else
        this->action_time_ = ANSWER_TIME;
}

template <typename T>
inline Assistant<T>::operator std::string() const noexcept
{
    return std::format("Assistant {} {} [{}]", this->name_, this->surname_, this->id_);
}
