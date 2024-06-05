#include "invoice.hpp"

Invoice::Invoice(const unsigned int &client_id) noexcept : client_id_{client_id} {}
unsigned int Invoice::client_id() const noexcept
{
    return this->client_id_;
}