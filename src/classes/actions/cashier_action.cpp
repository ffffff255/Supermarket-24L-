#include "cashier_action.hpp"

uint_fast8_t time(const CashierAction &action)
{
    switch (action)
    {
    case CashierAction::Nothing:
        return 0;
    case CashierAction::AcceptNewClient:
        return 2;
    case CashierAction::GiveReceipt:
        return 3;
    default: // ScanProduct
        return 1;
    }
}