#pragma once

#include <cstdint>

namespace shop {

struct OrderPlaced {
    std::uint64_t order_id;
    std::uint64_t total_cents;
};

}  // namespace shop
