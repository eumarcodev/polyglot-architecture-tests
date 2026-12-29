#pragma once

#include <optional>
#include <vector>

#include "features/billing/application/issue_invoice.hpp"

namespace shop::billing {

class InMemoryInvoiceRepository : public InvoiceRepository {
public:
    void save(Invoice invoice) override { saved_.push_back(invoice); }

    std::optional<Invoice> find_by_order(std::uint64_t order_id) const override {
        for (const auto& invoice : saved_) {
            if (invoice.order_id == order_id) {
                return invoice;
            }
        }
        return std::nullopt;
    }

private:
    std::vector<Invoice> saved_;
};

}  // namespace shop::billing
