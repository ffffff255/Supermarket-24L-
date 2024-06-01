#include "errors.hpp"
#include "output.hpp"

Output::Output(const std::string &output_filename = "output.txt")
{
    this->file_.open(output_filename);
    if (!this->file_.is_open())
        throw FileError("Could not open output file");
}

Output::~Output()
{
    this->file_.close();
}
