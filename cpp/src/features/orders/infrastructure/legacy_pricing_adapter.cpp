#include "features/orders/infrastructure/legacy_pricing_adapter.hpp"

#include "legacy/price_calculator.hpp"

namespace shop::orders {

std::uint64_t LegacyPricingAdapter::unit_price_cents(const std::string& sku) const {
    return legacy::unit_price_cents(sku);
}

}  // namespace shop::orders
