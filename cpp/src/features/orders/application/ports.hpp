#pragma once

#include <cstdint>
#include <string>

#include "features/orders/domain/order.hpp"

namespace shop::orders {

struct OrderRepository {
    virtual ~OrderRepository() = default;
    virtual std::uint64_t next_id() const = 0;
    virtual void save(Order order) = 0;
};

struct Pricing {
    virtual ~Pricing() = default;
    virtual std::uint64_t unit_price_cents(const std::string& sku) const = 0;
};

}  // namespace shop::orders
