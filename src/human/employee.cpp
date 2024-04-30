#include "employee.hpp"
Employee::~Employee() {}
Employee::Employee(const std::string &first_name, const std::string &last_name, const unsigned int &id) : Human{first_name, last_name, id} {}
// void Employee::handle_client(Client &client) {}