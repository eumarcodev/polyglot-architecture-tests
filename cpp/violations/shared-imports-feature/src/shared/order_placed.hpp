#pragma once

#include <cstdint>

#include "features/billing/domain/invoice.hpp"

namespace shop {

struct OrderPlaced {
    std::uint64_t order_id;
    std::uint64_t total_cents;
};

}  // namespace shop
