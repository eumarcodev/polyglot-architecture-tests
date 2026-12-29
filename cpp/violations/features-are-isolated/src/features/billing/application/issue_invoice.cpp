#include "features/billing/application/issue_invoice.hpp"

#include "features/orders/domain/order.hpp"

namespace shop::billing {

void issue_invoice(InvoiceRepository& invoices, const OrderPlaced& order) {
    const orders::Order copy{order.order_id, {}, order.total_cents};
    invoices.save({copy.id, copy.total_cents});
}

}  // namespace shop::billing
