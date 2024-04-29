#include "customer_service_point.hpp"

class HelpDesk : public CustomerServicePoint
{
public:
    void handle_client(Client &client);
};