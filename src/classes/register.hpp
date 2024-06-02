#pragma once
#include <queue>
#include <optional>
#include <memory>
#include "../human/cashier.hpp"
#include "../human/client.hpp"
#include "../bill/bill.hpp"

template <typename T = uint_fast32_t>
class Register
{
private:
    bool open_;
    std::queue<std::unique_ptr<Client<T>>> queue_;
    std::vector<std::unique_ptr<Bill>> bills_;
    std::optional<std::unique_ptr<Bill>> current_bill_;

public:
    Register() noexcept;
    const bool &is_open() const noexcept;
    unsigned short queue_len() const noexcept;
};