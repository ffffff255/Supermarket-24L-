#pragma once
#include <stdexcept>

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