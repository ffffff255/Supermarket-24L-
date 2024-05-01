#include "human.hpp"
#include <stdexcept>
void Human::validate_name(const std::string &first_name, const std::string &last_name)
{
    if (first_name == "")
    {
        throw std::invalid_argument("First name cannot be empty");
    }
    else if (last_name == "")
    {
        throw std::invalid_argument("Last name cannot be empty");
    }
}
Human::Human(const std::string &first_name, const std::string &last_name, const unsigned int &id) : id{id}
{
    validate_name(first_name, last_name);

    this->first_name = first_name;
    this->last_name = last_name;
}
void Human::set_first_name(const std::string &first_name)
{
    this->first_name = first_name;
}
void Human::set_id(const unsigned int &id)
{
    this->id = id;
}
void Human::set_last_name(const std::string &last_name)
{
    this->last_name = last_name;
}
std::string Human::get_first_name() const
{
    return this->first_name;
}
std::string Human::get_last_name() const
{
    return this->last_name;
}
unsigned int Human::get_id() const
{
    return this->id;
}
bool Human::operator==(const Human &rh) const
{
    return rh.get_first_name() == this->first_name && rh.get_last_name() == this->last_name && this->id == rh.get_id();
}
Human::~Human() {}