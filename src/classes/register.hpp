#pragma once
#include "./human/client.hpp"
#include "./receipt/receipt.hpp"

template <typename T = uint_fast32_t>
class Register
{
private:
    bool open_;
    ClientQueue<T> queue_;
    std::vector<std::unique_ptr<Receipt>> receipts_;

public:
    Register() noexcept;
    const bool &is_open() const noexcept;
    void open() noexcept;
    void close() noexcept;
    const std::vector<std::unique_ptr<Receipt>> &receipts() const noexcept;
    void join_queue(std::unique_ptr<Client<T>> client);
    unsigned short queue_len() const noexcept;
    void add_receipt(std::unique_ptr<Receipt> receipt) noexcept;
    void clear_receipts() noexcept;
    ClientQueue<T> &get_queue();
};

template <typename T>
inline Register<T>::Register() noexcept : open_{false} {}

template <typename T>
inline const bool &Register<T>::is_open() const noexcept
{
    return this->open_;
}

template <typename T>
ClientQueue<T> &Register<T>::get_queue()
{
    return this->queue_;
}

template <typename T>
void Register<T>::open() noexcept
{
    this->open_ = true;
}

template <typename T>
void Register<T>::close() noexcept
{
    this->open_ = false;
}

template <typename T>
inline const std::vector<std::unique_ptr<Receipt>> &Register<T>::receipts() const noexcept
{
    return this->receipts_;
}

template <typename T>
inline void Register<T>::join_queue(std::unique_ptr<Client<T>> client)
{
    if (client == nullptr)
        throw NullPtrError("A register received a null client ptr");
    this->queue_.push(std::move(client));
}

template <typename T>
inline unsigned short Register<T>::queue_len() const noexcept
{
    return this->queue_.size();
}

template <typename T>
inline void Register<T>::clear_receipts() noexcept
{
    this->receipts_.clear();
}

template <typename T>
inline void Register<T>::add_receipt(std::unique_ptr<Receipt> receipt) noexcept
{
    this->receipts_.push_back(std::move(receipt));
}