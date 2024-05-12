#include "customer_service_point.hpp"

bool CustomerServicePoint::is_open() const noexcept
{
    return this->employee != nullptr;
}

void CustomerServicePoint::close_point() noexcept
{
    this->employee.reset();
}

void CustomerServicePoint::add_client(std::unique_ptr<Client> client)
{
    // TODO probably change how this works
    client->set_location(Location::ServicePoint);
    this->client_queue.push(std::move(client));
}

void CustomerServicePoint::handle_client() {}

unsigned int CustomerServicePoint::queue_length() const noexcept
{
    return client_queue.size();
}
