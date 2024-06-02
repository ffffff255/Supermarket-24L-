#include <stdexcept> // replace with custom error inclusion?
#include <vector>
#include "../errors.hpp"
#include "human.hpp"

void Human::validate_name_(const std::string &name)
{
    if (name.empty())
        throw std::invalid_argument("Name cannot be empty");
}

void Human::validate_pointer_(const std::shared_ptr<void> &ptr)
{
    if (ptr == nullptr)
        throw NullPtrError("");
}

unsigned int Human::n_{0};

Human::Human(const std::string &name, const std::string &surname) : action_time_{0}
{
    validate_name_(name);
    validate_name_(surname);
    this->id_ = Human::n_++;
    this->name_ = name;
    this->surname_ = surname;
}

const unsigned int &Human::id() const noexcept
{
    return this->id_;
}

const std::string &Human::name() const noexcept
{
    return this->name_;
}

const std::string &Human::surname() const noexcept
{
    return this->surname_;
}

void Human::set_name(const std::string &new_name)
{
    validate_name_(new_name);
    this->name_ = new_name;
}

void Human::set_surname(const std::string &new_surname)
{
    validate_name_(new_surname);
    this->surname_ = new_surname;
}

bool Human::action_completed() const noexcept
{
    return this->action_time_ == 0;
}

bool Human::operator==(const Human &rh) const noexcept
{
    return this->id_ == rh.id();
}

Human::~Human()
{
    --(Human::n_);
}
