#include "customer_service_point.hpp"

bool CustomerServicePoint::is_open()
{
    return this->employee.has_value();
}
void CustomerServicePoint::close_point()
{
    this->employee.reset();
}
void CustomerServicePoint::add_client(Client &client)
{
    client.set_location(Location::ServicePoint);
    this->client_queue.push(std::make_unique<Client>(client));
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
