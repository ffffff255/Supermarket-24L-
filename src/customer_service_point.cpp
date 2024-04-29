#include "customer_service_point.hpp"
void CustomerServicePoint::assign_employee(const Employee &employee)
{
    this->employee = std::make_unique<Employee>(employee);
}
bool CustomerServicePoint::is_open() const
{
    return this->employee.has_value();
}
void CustomerServicePoint::close_point()
{
    this->employee.reset();
}
void CustomerServicePoint::add_client(Client &client)
{
    this->client_queue.push(std::make_unique<Client>(client));
}
CustomerServicePoint::CustomerServicePoint()
{
    this->employee = std::nullopt;
};
void CustomerServicePoint::handle_client() {}

CustomerServicePoint::~CustomerServicePoint() {}