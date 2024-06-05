#pragma once
#include "receipt.hpp"

class Invoice : public Receipt
{
private:
    unsigned int client_id_;

public:
    Invoice(const unsigned int &client_id) noexcept;
    unsigned int client_id() const noexcept;
};