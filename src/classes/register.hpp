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
    bool open_;
    std::queue<std::unique_ptr<Client>> queue_;
    std::vector<std::unique_ptr<Bill>> bills_;
    std::optional<std::unique_ptr<Bill>> current_bill_;

public:
    Register() noexcept;
    // handle first client in queue
    void handle_client();
};