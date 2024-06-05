#include <format>
#include "errors.hpp"

FileError::FileError(const std::string &msg) : std::invalid_argument(msg) {}

ConfigDataError::ConfigDataError(const std::string &msg) : std::invalid_argument(msg) {}

InputStreamError::InputStreamError(const std::string &msg) : std::invalid_argument(msg) {}

RangeError::RangeError(const std::string &msg) : std::invalid_argument(msg) {}

MinimumEmployeeError::MinimumEmployeeError(const std::string &msg) : std::invalid_argument(msg) {}

EmptyNameError::EmptyNameError() : std::invalid_argument("Names cannot be empty") {}

NoOpenRegistersError::NoOpenRegistersError() : std::invalid_argument("Supermarket must have at least 1 open register for clients") {}

EmptyProductStockError::EmptyProductStockError(const std::string &msg) : std::invalid_argument(msg) {}

ProductNotFoundError::ProductNotFoundError(const Product &product) : std::invalid_argument(std::format("Failed to find {} in the product stock", std::string(product))) {}

NullPtrError::NullPtrError(const std::string &msg) : std::invalid_argument(msg) {}

EmptyCartError::EmptyCartError(const std::string &msg) : std::invalid_argument(msg) {}

EmptyQueueError::EmptyQueueError() : std::invalid_argument("Attempted to remove client from an empty queue") {}
