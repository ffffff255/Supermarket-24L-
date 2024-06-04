#pragma once
#include "bill.hpp"

class Invoice : public Bill
{
private:
    unsigned int client_id;

public:
    Invoice(const unsigned int &client_id) noexcept;
};