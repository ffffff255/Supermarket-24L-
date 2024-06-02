#include "employee.hpp"

Employee::Employee(const std::string &name, const std::string &surname) : Human(name, surname) {}
Employee::~Employee() {}
void Employee::work() {}
void Employee::assign_task(std::shared_ptr<Supermarket<>> supermarket) {}