#include "human/cashier.hpp"
#include "human/client.hpp"
#include "customer_service_point.hpp"
#include <queue>
#include <optional>
#include <memory>

class Register : public CustomerServicePoint
{
private:
    std::optional<std::unique_ptr<Employee>> employee;
    std::queue<std::shared_ptr<Client>> client_queue;
    void assign_employee(const Employee &employee);

public:
    Register();
    // TODO for now it's a void
    // The client we will be handling is the first one in the queue
    void handle_client();
    // bool is_open() const;
    // TODO Maybe change the argument type to pointer
    void assign_cashier(const Cashier &cashier);
    // Abandon in class hierarchy
    void close_register();
};