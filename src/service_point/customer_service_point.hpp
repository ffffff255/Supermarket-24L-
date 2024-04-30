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
    std::optional<std::shared_ptr<Employee>> employee;
    std::queue<std::shared_ptr<Client>> client_queue;

public:
    unsigned int queue_length() const;
    CustomerServicePoint();
    // TODO for now it's a void
    // The client we will be handling is the first one in the queue
    virtual void handle_client();
    bool is_open();
    // TODO Maybe change the argument type to pointer
    // Abandon in class hierarchy
    void close_point();
    void add_client(std::shared_ptr<Client> client);
    virtual ~CustomerServicePoint();
};