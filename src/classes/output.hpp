#pragma once
#include <optional>
#include <fstream>
#include <iostream>
// class for parallel cout and file << operations
class Output
{
private:
    std::ofstream file_;

public:
    Output(std::optional<const std::string> output_filename);
    template <typename T>
    Output &operator<<(const T &obj);
    ~Output();
};

template <typename T>
inline Output &Output::operator<<(const T &obj)
{
    std::cout << obj;
    this->file_ << obj;
    return *this;
}
