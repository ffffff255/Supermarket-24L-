#include "errors.hpp"

FileError::FileError(const std::string &msg) : std::invalid_argument(msg) {}

NullPtrError::NullPtrError() : std::invalid_argument("Argument doesn't point to an object") {}
