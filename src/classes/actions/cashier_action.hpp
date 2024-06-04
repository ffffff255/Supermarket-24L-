#pragma once
#include <cstdint>

enum class CashierAction : uint_fast8_t
{
    Nothing,
    AcceptNewClient,
    ScanProduct,
    GiveReceipt
};

uint_fast8_t time(const CashierAction &action);