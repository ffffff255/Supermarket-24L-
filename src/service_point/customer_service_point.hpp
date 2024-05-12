#include "../human/employee.hpp"
#include "../human/client.hpp"
#include <queue>
#include <optional>
#include <memory>
#pragma once

class CustomerServicePoint
{
protected:
    // Cashier is optional to allow the register to not have a cashier
    // Can't get it to compile with unique_ptr
    std::unique_ptr<Employee> employee;
    std::queue<std::unique_ptr<Client>> client_queue;

public:
    unsigned int queue_length() const noexcept;
    CustomerServicePoint() noexcept = default;
    // TODO for now it's a void
    // The client we will be handling is the first one in the queue
    virtual void handle_client();
    bool is_open() const noexcept;
    // TODO Maybe change the argument type to pointer
    // Abandon in class hierarchy
    void close_point() noexcept;
    void add_client(std::unique_ptr<Client> client);
    virtual ~CustomerServicePoint() = default;
};