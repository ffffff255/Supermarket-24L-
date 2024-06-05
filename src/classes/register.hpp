#pragma once
#include "./human/client.hpp"
#include "./receipt/receipt.hpp"

using RegisterContents = std::deque<std::unique_ptr<Receipt>>;

template <typename T = uint_fast32_t>
class Register
{
private:
    bool open_;
    ClientQueue<T> queue_;
    RegisterContents receipts_;

public:
    Register() noexcept;
    const bool &is_open() const noexcept;
    const ClientQueue<T> &queue() const noexcept;
    void open() noexcept;
    void close() noexcept;
    const RegisterContents &receipts() const noexcept;
    void join_queue(std::unique_ptr<Client<T>> client);
    std::unique_ptr<Client<T>> pop_queue();
    unsigned short queue_len() const noexcept;
    void add_receipt(std::unique_ptr<Receipt> receipt);
    void clear_receipts() noexcept;
    std::unique_ptr<Receipt> pop_receipt() noexcept;
};

template <typename T>
inline Register<T>::Register() noexcept : open_{false} {}
template <typename T>
std::unique_ptr<Receipt> Register<T>::pop_receipt() noexcept
{
    auto receipt = std::move(this->receipts_.back());
    this->receipts_.pop_back();
    return receipt;
}

template <typename T>
inline const bool &Register<T>::is_open() const noexcept
{
    return this->open_;
}

template <typename T>
inline const ClientQueue<T> &Register<T>::queue() const noexcept
{
    return this->queue_;
}

template <typename T>
inline void Register<T>::open() noexcept
{
    this->open_ = true;
}

template <typename T>
inline void Register<T>::close() noexcept
{
    this->open_ = false;
}

template <typename T>
inline const RegisterContents &Register<T>::receipts() const noexcept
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
inline std::unique_ptr<Client<T>> Register<T>::pop_queue()
{
    if (this->queue_.empty())
        throw EmptyQueueError();
    auto client = std::move(this->queue_.front());
    this->queue_.pop();
    return client;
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
inline void Register<T>::add_receipt(std::unique_ptr<Receipt> receipt)
{
    if (receipt == nullptr)
        throw NullPtrError("A register received a null receipt ptr");
    this->receipts_.push_back(std::move(receipt));
}