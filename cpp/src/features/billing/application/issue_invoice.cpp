#include "features/billing/application/issue_invoice.hpp"

namespace shop::billing {

void issue_invoice(InvoiceRepository& invoices, const OrderPlaced& order) {
    invoices.save({order.order_id, order.total_cents});
}

}  // namespace shop::billing
