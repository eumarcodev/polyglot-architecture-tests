#include "features/billing/application/issue_invoice.hpp"

#include "legacy/price_calculator.hpp"

namespace shop::billing {

void issue_invoice(InvoiceRepository& invoices, const OrderPlaced& order) {
    invoices.save({order.order_id, legacy::unit_price_cents("BOOK")});
}

}  // namespace shop::billing
