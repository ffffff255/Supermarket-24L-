#include "../human/cashier.hpp"
#include "../human/client.hpp"
#include "../bill/bill.hpp"
#include "customer_service_point.hpp"
#include <queue>
#include <optional>
#include <memory>

class Register : public CustomerServicePoint
{
private:
    std::optional<std::shared_ptr<Cashier>> cashier;
    std::vector<std::shared_ptr<Bill>> bills;
    std::optional<std::shared_ptr<Bill>> current_bill;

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