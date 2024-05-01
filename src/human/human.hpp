#include <string>
#pragma once
class Human
{
protected:
    static void validate_name(const std::string &first_name, const std::string &last_name);
    unsigned int id;
    std::string first_name;
    std::string last_name;

public:
    Human(const std::string &first_name, const std::string &last_name, const unsigned int &id);
    void set_first_name(const std::string &first_name);
    void set_last_name(const std::string &last_name);
    void set_id(const unsigned int &id);
    std::string get_first_name() const;
    std::string get_last_name() const;
    unsigned int get_id() const;
    bool operator==(const Human &rh) const;
    virtual ~Human();
};