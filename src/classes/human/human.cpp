#include <vector>
#include "../errors.hpp"
#include "human.hpp"

inline void Human::validate_name_(const std::string &name)
{
    if (name.empty())
        throw EmptyNameError();
}

unsigned int Human::n_{0};

inline Human::Human(const std::string &name, const std::string &surname) : action_time_{0}
{
    validate_name_(name);
    validate_name_(surname);
    this->id_ = Human::n_++;
    this->name_ = name;
    this->surname_ = surname;
}

inline const unsigned int &Human::id() const noexcept
{
    return this->id_;
}

inline const std::string &Human::name() const noexcept
{
    return this->name_;
}

inline const std::string &Human::surname() const noexcept
{
    return this->surname_;
}

inline void Human::set_name(const std::string &new_name)
{
    validate_name_(new_name);
    this->name_ = new_name;
}

inline void Human::set_surname(const std::string &new_surname)
{
    validate_name_(new_surname);
    this->surname_ = new_surname;
}

inline bool Human::action_completed() const noexcept
{
    return this->action_time_ == 0;
}

inline bool Human::operator==(const Human &rh) const noexcept
{
    return this->id_ == rh.id();
}

inline Human::~Human()
{
    --(Human::n_);
}
