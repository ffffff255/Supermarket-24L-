#include "human/employee.hpp"
#include "human/client.hpp"
#include <queue>
#include <optional>
#include <memory>
class CustomerServicePoint
{
private:
    // Cashier is optional to allow the register to not have a cashier
    std::optional<std::shared_ptr<Employee>> employee;
    std::queue<std::shared_ptr<Client>> client_queue;

    void assign_employee(const Employee &employee);

public:
    CustomerServicePoint();
    // TODO for now it's a void
    // The client we will be handling is the first one in the queue
    virtual void handle_client();
    bool is_open() const;
    // TODO Maybe change the argument type to pointer
    // Abandon in class hierarchy
    void close_point();
    void add_client(Client &client);
    virtual ~CustomerServicePoint();
};