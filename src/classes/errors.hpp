#pragma once
#include <stdexcept>
#include <string>

class FileError : public std::invalid_argument
{
public:
    FileError(const std::string &msg);
};

class NullPtrError : public std::invalid_argument
{
public:
    NullPtrError();
};