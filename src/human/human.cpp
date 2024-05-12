#include "human.hpp"
#include <stdexcept>

void Human::validate_name(const std::string &name)
{
    if (name.empty()) throw std::invalid_argument("Name cannot be empty");
}

Human::Human(const std::string &first_name, const std::string &last_name, const unsigned int &id) : id{id}
{
    validate_name(first_name);
    validate_name(last_name);
    this->first_name = first_name;
    this->last_name = last_name;
}

void Human::set_first_name(const std::string &first_name)
{
    validate_name(first_name);
    this->first_name = first_name;
}

void Human::set_id(const unsigned int &id)
{
    this->id = id;
}

void Human::set_last_name(const std::string &last_name)
{
    validate_name(last_name);
    this->last_name = last_name;
}

const std::string &Human::get_first_name() const noexcept
{
    return this->first_name;
}

const std::string &Human::get_last_name() const noexcept
{
    return this->last_name;
}

const unsigned int &Human::get_id() const noexcept
{
    return this->id;
}