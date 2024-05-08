#include "errors.hpp"

RegisterAmountError::RegisterAmountError(const std::string &msg) : message(msg)
{
}
const char *RegisterAmountError::what() const throw()
{
    return this->message.c_str();
}
HelpdeskAmountError::HelpdeskAmountError(const std::string &msg) : message(msg)
{
}
const char *RegisterAmountError::what() const throw()
{
    return this->message.c_str();
}