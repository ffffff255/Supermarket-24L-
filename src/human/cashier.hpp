#include "employee.hpp"
class Cashier : public Employee
{
public:
    void handle_client(Client &client);
};