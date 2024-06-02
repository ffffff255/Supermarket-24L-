#pragma once
#include "client.hpp"
#include "employee.hpp"

template <typename T = uint_fast32_t>
class Assistant : public Employee
{
private:
    std::shared_ptr<ClientQueue<T>> help_queue_;

public:
    Assistant(const std::string &name, const std::string &surname, const std::shared_ptr<ClientQueue<T>> &help_q);
    void work(const std::optional<Output> &output) override;
};