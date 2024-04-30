#include "customer_service_point.hpp"

bool CustomerServicePoint::is_open()
{
    return this->employee.has_value();
}
void CustomerServicePoint::close_point()
{
    this->employee.reset();
}
void CustomerServicePoint::add_client(std::shared_ptr<Client> client)
{
    // TODO probably change how this works
    client->set_location(Location::ServicePoint);
    this->client_queue.push(client);
}
CustomerServicePoint::CustomerServicePoint()
{
    this->employee = std::nullopt;
};
void CustomerServicePoint::handle_client() {}

CustomerServicePoint::~CustomerServicePoint() {}
unsigned int CustomerServicePoint::queue_length() const
{
    return client_queue.size();
}
