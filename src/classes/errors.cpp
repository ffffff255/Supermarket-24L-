#include "errors.hpp"

FileError::FileError(const std::string &msg) : std::invalid_argument(msg) {}
