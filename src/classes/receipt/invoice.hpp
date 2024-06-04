#pragma once
#include "receipt.hpp"

class Invoice : public Receipt
{
private:
    unsigned int client_id;

public:
    Invoice(const unsigned int &client_id) noexcept;
};