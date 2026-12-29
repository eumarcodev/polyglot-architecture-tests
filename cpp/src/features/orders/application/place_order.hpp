#pragma once

#include <vector>

#include "features/orders/application/ports.hpp"
#include "shared/order_placed.hpp"

namespace shop::orders {

OrderPlaced place_order(OrderRepository& orders, const Pricing& pricing, std::vector<OrderLine> lines);

}  // namespace shop::orders
