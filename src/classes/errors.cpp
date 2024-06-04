#include <format>
#include "errors.hpp"

FileError::FileError(const std::string &msg) : std::invalid_argument(msg) {}

EmptyNameError::EmptyNameError() : std::invalid_argument("Names cannot be empty") {}

NoOpenRegistersError::NoOpenRegistersError() : std::invalid_argument("Supermarket must have at least 1 open register for clients") {}

EmptyProductStockError::EmptyProductStockError() : std::invalid_argument("Supermarket must declare at least 1 product entry in its stock") {}

ProductNotFoundError::ProductNotFoundError(const Product &product) : std::invalid_argument(std::format("Failed to find {} in the product stock", std::string(product))) {}

NullPtrError::NullPtrError(const std::string &msg) : std::invalid_argument(msg) {}

EmptyCartError::EmptyCartError(const std::string &msg) : std::invalid_argument(msg) {}

EmptyQueueError::EmptyQueueError() : std::invalid_argument("Attempted to remove client from an empty queue") {}
