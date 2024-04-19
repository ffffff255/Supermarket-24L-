#include "human.hpp"
#include "client.hpp"
class Employee : public Human
{
public:
    virtual void handle_client(Client &client);
};