#include "errors.hpp"
#include "output.hpp"

Output::Output(const std::string &output_filename = "output.txt")
{
    this->file.open(output_filename);
    if (!this->file.is_open())
        throw FileError("Could not open output file");
}

Output::~Output()
{
    this->file.close();
}
