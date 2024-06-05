#pragma once
#include <stdexcept>
#include "product.hpp"

class FileError : public std::invalid_argument
{
public:
    FileError(const std::string &msg);
};

class ConfigDataError : public std::invalid_argument
{
public:
    ConfigDataError(const std::string &msg);
};

class InputStreamError : public std::invalid_argument
{
public:
    InputStreamError(const std::string &msg);
};

class RangeError : public std::invalid_argument
{
public:
    RangeError(const std::string &msg);
};

class MinimumEmployeeError : public std::invalid_argument
{
public:
    MinimumEmployeeError(const std::string &msg);
};

class EmptyNameError : public std::invalid_argument
{
public:
    EmptyNameError();
};

class NoOpenRegistersError : public std::invalid_argument
{
public:
    NoOpenRegistersError();
};

class EmptyProductStockError : public std::invalid_argument
{
public:
    EmptyProductStockError(const std::string &msg);
};

class ProductNotFoundError : public std::invalid_argument
{
public:
    ProductNotFoundError(const Product &product);
};

class NullPtrError : public std::invalid_argument
{
public:
    NullPtrError(const std::string &msg);
};

class EmptyCartError : public std::invalid_argument
{
public:
    EmptyCartError(const std::string &msg);
};

class EmptyQueueError : public std::invalid_argument
{
public:
    EmptyQueueError();
};
