#include "../human/cashier.hpp"
#include "../human/client.hpp"
#include "../bill/bill.hpp"
#include "customer_service_point.hpp"
#include <queue>
#include <optional>
#include <memory>

class Register : public CustomerServicePoint
{
    friend class Supermarket;

private:
    std::optional<std::unique_ptr<Cashier>> employee;
    std::vector<std::unique_ptr<Bill>> bills;
    std::optional<std::unique_ptr<Bill>> current_bill;

public:
    Register() noexcept;
    // The client we will be handling is the first one in the queue
    void handle_client();
    // TODO Maybe change the argument type to pointer
    void assign_cashier(std::unique_ptr<Cashier> cashier) noexcept;
};