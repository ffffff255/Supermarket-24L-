#pragma once
#include "./human/client.hpp"
#include "./bill/bill.hpp"

template <typename T = uint_fast32_t>
class Register
{
private:
    bool open_;
    ClientQueue<T> queue_;
    std::vector<std::unique_ptr<Bill>> bills_;

public:
    Register() noexcept;
    const bool &is_open() const noexcept;
    void open() noexcept;
    void close() noexcept;
    const std::vector<std::unique_ptr<Bill>> &bills() const noexcept;
    void join_queue(std::unique_ptr<Client<T>> client);
    unsigned short queue_len() const noexcept;
    void add_bill(std::unique_ptr<Bill> bill) noexcept;
    void clear_bills() noexcept;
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
inline const std::vector<std::unique_ptr<Bill>> &Register<T>::bills() const noexcept
{
    return this->bills_;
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
inline void Register<T>::clear_bills() noexcept
{
    this->bills_.clear();
}

template <typename T>
inline void Register<T>::add_bill(std::unique_ptr<Bill> bill) noexcept
{
    this->bills_.push_back(std::move(bill));
}