#include "errors.hpp"

RegisterAmountError::RegisterAmountError(const std::string &msg) : std::invalid_argument(msg) {}

HelpdeskAmountError::HelpdeskAmountError(const std::string &msg) : std::invalid_argument(msg) {}

FileError::FileError(const std::string &msg) : std::invalid_argument(msg) {}
