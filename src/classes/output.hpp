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
    template <typename T>
    Output &operator<<(const T &obj);
    ~Output();
};
