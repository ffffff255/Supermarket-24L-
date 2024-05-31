#pragma once
#include <queue>
#include <optional>
#include <memory>
#include "../human/cashier.hpp"
#include "../human/client.hpp"
#include "../bill/bill.hpp"

class Register
{
    friend class Supermarket;

private:
    bool active;
    std::vector<std::unique_ptr<Bill>> bills;
    std::optional<std::unique_ptr<Bill>> current_bill;

public:
    Register() noexcept;
    // handle first client in queue
    void handle_client();
};