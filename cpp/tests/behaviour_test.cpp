#include <cstdlib>

#include "features/billing/infrastructure/in_memory_invoice_repository.hpp"
#include "features/orders/application/place_order.hpp"
#include "features/orders/infrastructure/in_memory_order_repository.hpp"
#include "features/orders/infrastructure/legacy_pricing_adapter.hpp"

int main() {
    shop::orders::InMemoryOrderRepository orders;
    shop::billing::InMemoryInvoiceRepository invoices;

    const auto placed = shop::orders::place_order(orders, shop::orders::LegacyPricingAdapter{}, {{"BOOK", 2}});
    shop::billing::issue_invoice(invoices, placed);

    const auto invoice = invoices.find_by_order(placed.order_id);
    return invoice && invoice->amount_cents == 6000 ? EXIT_SUCCESS : EXIT_FAILURE;
}
