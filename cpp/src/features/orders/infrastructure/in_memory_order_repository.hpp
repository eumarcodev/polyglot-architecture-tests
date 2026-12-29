#pragma once

#include <utility>
#include <vector>

#include "features/orders/application/ports.hpp"

namespace shop::orders {

class InMemoryOrderRepository : public OrderRepository {
public:
    std::uint64_t next_id() const override { return saved_.size() + 1; }
    void save(Order order) override { saved_.push_back(std::move(order)); }

private:
    std::vector<Order> saved_;
};

}  // namespace shop::orders
