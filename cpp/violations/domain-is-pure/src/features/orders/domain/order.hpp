#pragma once

#include <cstdint>
#include <fstream>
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

    void export_to(const std::string& path) const { std::ofstream(path) << id << ' ' << total_cents; }
};

}  // namespace shop::orders
