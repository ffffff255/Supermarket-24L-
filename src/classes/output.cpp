#include "errors.hpp"
#include "output.hpp"

Output::Output(const std::string &output_filename = "output.txt")
{
    this->file_.open(output_filename);
    if (!this->file_.is_open())
        throw FileError("Could not open output file");
}

template <typename T>
Output &Output::operator<<(const T &obj)
{
    std::cout << obj;
    this->file_ << obj;
    return *this;
}

Output::~Output()
{
    this->file_.close();
}
