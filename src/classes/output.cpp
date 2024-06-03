#include "errors.hpp"
#include "output.hpp"

Output::Output(std::optional<const std::string>output_filename)
{
    std::string path = output_filename.value_or("output.txt");
    this->file_.open(path);
    if (!this->file_.is_open())
        throw FileError("Failed to open output file");
}

Output::~Output()
{
    this->file_.close();
}
