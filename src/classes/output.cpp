#include "errors.hpp"
#include "output.hpp"

Output::Output(std::optional<const std::string> output_filename, const unsigned int &millis_delay) : millis_delay_{millis_delay}
{
    std::string path = output_filename.value_or("output.txt");
    this->file_ = std::ofstream(path);
    if (!this->file_.is_open())
        throw FileError("Failed to open output file");
}

Output::~Output()
{
    this->file_.close();
}
