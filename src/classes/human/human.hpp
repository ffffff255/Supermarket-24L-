#pragma once
#include <string>

using RandomType = std::minstd_rand;

class Human
{
protected:
    static void validate_name_(const std::string &name);
    static unsigned int n_;
    unsigned int id_;
    std::string name_;
    std::string surname_;
    uint_fast8_t action_time_; // used to measure time required for certain actions

public:
    Human(const std::string &name, const std::string &surname);
    void set_name(const std::string &new_name);
    void set_surname(const std::string &new_surname);
    const std::string &name() const noexcept;
    const std::string &surname() const noexcept;
    const unsigned int &id() const noexcept;
    bool operator==(const Human &rh) const noexcept;
    virtual ~Human();
};