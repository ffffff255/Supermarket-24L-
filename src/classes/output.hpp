#pragma once
#include <fstream>
#include <iostream>
// class for parallel cout and file << operations
class Output
{
private:
    std::ofstream file_;

public:
    Output(const std::string &output_filename);
    ~Output();
    template <typename T>
    Output &operator<<(const T &obj);
};

template <typename T>
inline Output &Output::operator<<(const T &obj)
{
    std::cout << obj;
    this->file_ << obj;
}
