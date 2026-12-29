#pragma once

#include <optional>

#include "features/billing/domain/invoice.hpp"
#include "shared/order_placed.hpp"

namespace shop::billing {

struct InvoiceRepository {
    virtual ~InvoiceRepository() = default;
    virtual void save(Invoice invoice) = 0;
    virtual std::optional<Invoice> find_by_order(std::uint64_t order_id) const = 0;
};

void issue_invoice(InvoiceRepository& invoices, const OrderPlaced& order);

}  // namespace shop::billing
