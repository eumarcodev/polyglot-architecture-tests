#include "features/orders/application/place_order.hpp"

#include <utility>

namespace shop::orders {

OrderPlaced place_order(OrderRepository& orders, const Pricing& pricing, std::vector<OrderLine> lines) {
    const auto id = orders.next_id();
    std::uint64_t total = 0;
    for (const auto& line : lines) {
        total += pricing.unit_price_cents(line.sku) * line.quantity;
    }
    orders.save({id, std::move(lines), total});
    return {id, total};
}

}  // namespace shop::orders
