#include "legacy/price_calculator.hpp"

namespace shop::legacy {

std::uint64_t unit_price_cents(const std::string& sku) {
    return sku == "BOOK" ? 3000 : 1000;
}

}  // namespace shop::legacy
