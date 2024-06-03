#include <format>
#include "errors.hpp"

inline FileError::FileError(const std::string &msg) : std::invalid_argument(msg) {}

inline EmptyNameError::EmptyNameError() : std::invalid_argument("Names cannot be empty") {}

inline NoOpenRegistersError::NoOpenRegistersError() : std::invalid_argument("Supermarket must have at least 1 open register for clients") {}

inline EmptyProductStockError::EmptyProductStockError() : std::invalid_argument("Supermarket must declare at least 1 product entry in its stock") {}

inline ProductNotFoundError::ProductNotFoundError(const Product &product) : std::invalid_argument(std::format("Failed to find {} in the product stock", std::string(product))) {}

inline NullPtrError::NullPtrError(const std::string &msg) : std::invalid_argument(msg) {}
