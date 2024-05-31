#pragma once
#include <string>

using RandomType = std::minstd_rand;

class Human
{
protected:
    static void validate_name(const std::string &name);
    static unsigned int n;
    unsigned int id;
    std::string first_name;
    std::string last_name;

public:
    Human(const std::string &first_name, const std::string &last_name);
    Human(RandomType &random_engine);
    void set_first_name(const std::string &first_name);
    void set_last_name(const std::string &last_name);
    const std::string &get_first_name() const noexcept;
    const std::string &get_last_name() const noexcept;
    const unsigned int &get_id() const noexcept;
    bool operator==(const Human &rh) const noexcept;
    virtual ~Human();
};