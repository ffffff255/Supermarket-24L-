#include <format>
#include "product.hpp"
#include "errors.hpp"

FileError::FileError(const std::string &msg) : std::invalid_argument(msg) {}

EmptyProductStockError::EmptyProductStockError() : std::invalid_argument("Supermarket must declare at least 1 product entry in its stock") {}

ProductNotFoundError::ProductNotFoundError(const Product &product) : std::invalid_argument(std::format("Failed to find {} in the product stock", std::to_string(product))) {}

NullPtrError::NullPtrError(const std::string &msg) : std::invalid_argument(msg) {}
