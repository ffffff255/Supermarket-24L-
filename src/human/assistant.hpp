#include "employee.hpp"
class Assistant : public Employee
{
public:
    void handle_client(Client &client);
};