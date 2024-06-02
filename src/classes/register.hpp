#pragma once
#include <queue>
#include <optional>
#include <memory>
#include "../human/client.hpp"
#include "../bill/bill.hpp"

template <typename T = uint_fast32_t>
class Register
{
private:
    bool open_;
    ClientQueue<T> queue_;
    std::vector<std::unique_ptr<Bill>> bills_;
    std::optional<std::unique_ptr<Bill>> current_bill_;

public:
    Register() noexcept;
    const bool &is_open() const noexcept;
    const std::vector<std::unique_ptr<Bill>> &bills() const noexcept;
    void join_queue(std::unique_ptr<Client<T>> client);
    unsigned short queue_len() const noexcept;
    void clear_bills() noexcept;
};