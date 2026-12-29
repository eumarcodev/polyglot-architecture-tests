#pragma once

#include "features/orders/application/ports.hpp"

namespace shop::orders {

class LegacyPricingAdapter : public Pricing {
public:
    std::uint64_t unit_price_cents(const std::string& sku) const override;
};

}  // namespace shop::orders
