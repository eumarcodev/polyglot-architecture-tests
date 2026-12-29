#pragma once

#include <cstdint>

namespace shop::billing {

struct Invoice {
    std::uint64_t order_id;
    std::uint64_t amount_cents;
};

}  // namespace shop::billing
