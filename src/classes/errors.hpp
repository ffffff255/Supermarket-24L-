#pragma once
#include <stdexcept>
#include <string>

class RegisterAmountError : public std::invalid_argument
{
public:
    RegisterAmountError(const std::string &msg);
};

class HelpdeskAmountError : public std::invalid_argument
{
public:
    HelpdeskAmountError(const std::string &msg);
};

class FileError : public std::invalid_argument
{
public:
    FileError(const std::string &msg);
};