#include "assistant.hpp"

template <typename T>
Assistant<T>::Assistant(const std::string &name, const std::string &surname, const std::shared_ptr<ClientQueue<T>> &help_q) : Employee(name, surname)
{
    Human::validate_pointer_(help_q);
    this->help_queue_ = help_q;
}