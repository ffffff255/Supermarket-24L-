#include "errors.hpp"
#include "output.hpp"

#define DEFAULT_OUTPUT "output.txt"

Output::Output(const std::string &output_filename, const unsigned short &millis_delay) : millis_delay_{millis_delay}
{
    this->file_ = std::ofstream(output_filename);
    if (!this->file_.is_open())
        throw FileError("Failed to open output file");
}

Output::~Output()
{
    this->file_.close();
}
