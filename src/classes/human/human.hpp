#pragma once
#include <random>
#include <string>
#include <memory>

class Human
{
protected:
    static void validate_name_(const std::string &name);
    static void validate_pointer_(const std::shared_ptr<void> &ptr); // used by pretty much all subclasses
    static unsigned int n_;
    unsigned int id_;
    std::string name_;
    std::string surname_;
    uint_fast8_t action_time_; // used to measure time required for certain actions

public:
    Human(const std::string &name, const std::string &surname);
    const unsigned int &id() const noexcept;
    const std::string &name() const noexcept;
    const std::string &surname() const noexcept;
    void set_name(const std::string &new_name);
    void set_surname(const std::string &new_surname);
    bool action_completed() const noexcept;
    bool operator==(const Human &rh) const noexcept;
    virtual ~Human();
};