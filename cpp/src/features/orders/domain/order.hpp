#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace shop::orders {

struct OrderLine {
    std::string sku;
    std::uint64_t quantity;
};

struct Order {
    std::uint64_t id;
    std::vector<OrderLine> lines;
    std::uint64_t total_cents;
};

}  // namespace shop::orders
